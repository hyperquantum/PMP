/*
    Copyright (C) 2014-2026, Kevin André <hyperquantum@gmail.com>

    This file is part of PMP (Party Music Player).

    PMP is free software: you can redistribute it and/or modify it under the
    terms of the GNU General Public License as published by the Free Software
    Foundation, either version 3 of the License, or (at your option) any later
    version.

    PMP is distributed in the hope that it will be useful, but WITHOUT ANY
    WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS
    FOR A PARTICULAR PURPOSE.  See the GNU General Public License for more
    details.

    You should have received a copy of the GNU General Public License along
    with PMP.  If not, see <http://www.gnu.org/licenses/>.
*/

#include "generator.h"

#include "database.h"
#include "dynamictrackgenerator.h"
#include "history.h"
#include "playerqueue.h"
#include "randomtrackssource.h"
#include "resolver.h"
#include "trackrepetitionchecker.h"
#include "wavetrackgenerator.h"

#include <QtDebug>
#include <QTimer>

#include <algorithm>
#include <utility>

namespace PMP::Server
{
    namespace
    {
        static const int defaultNoRepetitionSpanSeconds = 60 * 60 /* one hour */;

        static const int desiredQueueLength = 10;
        static const int expandCount = 5;

        static const int minimumRefillWaitTimeMilliseconds = 100;
        static const int fixedGentleRefillWaitTimeBackOff = 10 * 1000; /* 10 seconds */
        static const int baselineRefillWaitTimeWithBackoffMilliseconds = 300;
        static const int maximumRefillWaitTimeMilliseconds = 4 * 60 * 1000; /* 4 min. */
    }

    Generator::Generator(PlayerQueue* queue, Resolver* resolver, History* history)
     : _randomTracksSource(new RandomTracksSource(this, resolver)),
       _repetitionChecker(new TrackRepetitionChecker(this, queue, history)),
       _regularTrackGenerator(new DynamicTrackGenerator(this, _randomTracksSource,
                                                        resolver, history,
                                                        _repetitionChecker)),
       _waveTrackGenerator(new WaveTrackGenerator(this, _randomTracksSource, resolver,
                                                  history, _repetitionChecker)),
       _queue(queue),
       _resolver(resolver),
       _history(history)
    {
        _criteria.setNoRepetitionSpanSeconds(defaultNoRepetitionSpanSeconds);
        _repetitionChecker->setNoRepetitionSpanSeconds(defaultNoRepetitionSpanSeconds);

        _regularTrackGenerator->setCriteria(_criteria);
        _waveTrackGenerator->setCriteria(_criteria);

        connect(
            _randomTracksSource, &RandomTracksSource::upcomingTrackNotification,
            this, &Generator::upcomingTrackNotification
        );
        connect(
            _queue, &PlayerQueue::entryRemoved,
            this, &Generator::queueEntryRemoved
        );
        connect(
            _waveTrackGenerator, &WaveTrackGenerator::waveStarted,
            this,
            [this]()
            {
                _waveActive = true;
                _waveProgress = -1;
                _waveProgressTotal = 0;
                Q_EMIT waveStarting();
            }
        );
        connect(
            _waveTrackGenerator, &WaveTrackGenerator::waveProgress,
            this,
            [this](int tracksDelivered, int tracksTotal)
            {
                _waveProgress = tracksDelivered;
                _waveProgressTotal = tracksTotal;
                Q_EMIT waveProgressChanged(tracksDelivered, tracksTotal);
            }
        );
        connect(
            _waveTrackGenerator, &WaveTrackGenerator::waveEnded,
            this,
            [this](bool completed)
            {
                _waveActive = false;
                Q_EMIT waveFinished(completed);
            }
        );
    }

    bool Generator::enabled() const
    {
        return _enabled;
    }

    bool Generator::waveActive() const
    {
        return _waveActive;
    }

    int Generator::waveProgress() const
    {
        return _waveProgress;
    }

    int Generator::waveProgressTotal() const
    {
        return _waveProgressTotal;
    }

    quint32 Generator::userPlayingFor() const
    {
        return _criteria.user();
    }

    int Generator::noRepetitionSpanSeconds() const
    {
        return _criteria.noRepetitionSpanSeconds();
    }

    History& Generator::history()
    {
        return *_history;
    }

    void Generator::enable()
    {
        if (_enabled)
            return; /* enabled already */

        qDebug() << "Generator enabled";
        _enabled = true;

        resetRefillBackOff();
        setDesiredUpcomingCount();

        _regularTrackGenerator->enable();

        checkQueueRefillNeeded();
        saveUserPreferences();

        Q_EMIT enabledChanged();
    }

    void Generator::disable()
    {
        if (!_enabled)
            return; /* disabled already */

        qDebug() << "Generator disabled";
        _enabled = false;

        _regularTrackGenerator->disable();
        _waveTrackGenerator->terminateWave();

        saveUserPreferences();

        Q_EMIT enabledChanged();
    }

    void Generator::requestQueueExpansion()
    {
        if (!_queue->canAddMoreEntries(expandCount))
            return;

        int generatedCount = 0;

        if (_waveActive)
        {
            auto tracks = _waveTrackGenerator->getTracks(expandCount);
            generatedCount += tracks.size();

            for (auto const& track : std::as_const(tracks))
            {
                _queue->enqueue(track);
            }

            if (generatedCount >= expandCount)
                return;
        }

        if (!_waveActive)
        {
            auto tracks = _regularTrackGenerator->getTracks(expandCount - generatedCount);
            generatedCount += tracks.size();

            for (auto const& track : std::as_const(tracks))
            {
                _queue->enqueue(track);
            }
        }

        if (generatedCount == expandCount)
        {
            qDebug() << "queue expansion successful: generated" << generatedCount
                     << "tracks";
        }
        else if (generatedCount == 0)
        {
            qWarning() << "queue expansion failed: nothing generated";
        }
        else if (generatedCount < expandCount)
        {
            qWarning() << "queue expansion failed: only generated" << generatedCount
                       << "tracks instead of" << expandCount;
        }
        else // generatedCount > expandCount
        {
            qWarning() << "queue expansion too big: generated" << generatedCount
                       << "tracks instead of" << expandCount;
        }
    }

    void Generator::startWave()
    {
        qDebug() << "Generator::startWave() called";

        if (_criteria.user() <= 0)
            return; // FAIL, need a user's scores for a wave

        _waveTrackGenerator->startWave();
    }

    void Generator::terminateWave()
    {
        qDebug() << "Generator::terminateWave() called";

        _waveTrackGenerator->terminateWave();
    }

    void Generator::currentTrackChanged(QSharedPointer<QueueEntry const> newTrack)
    {
        _repetitionChecker->currentTrackChanged(newTrack);
    }

    void Generator::setUserGeneratingFor(quint32 user)
    {
        if (_criteria.user() == user)
            return; /* no change */

        auto oldUser = _criteria.user();
        qDebug() << "Generator: changing user from" << oldUser << "to" << user;

        /* if a wave is active, terminate it because a wave is bound to a user */
        _waveTrackGenerator->terminateWave();

        loadAndApplyUserPreferences(user);
    }

    void Generator::setNoRepetitionSpanSeconds(int seconds)
    {
        if (_criteria.noRepetitionSpanSeconds() == seconds)
            return; /* no change */

        auto oldNoRepetitionSpan = _criteria.noRepetitionSpanSeconds();
        _criteria.setNoRepetitionSpanSeconds(seconds);

        qDebug() << "Generator: changing no-repetition span from" << oldNoRepetitionSpan
                 << "to" << seconds;

        _repetitionChecker->setNoRepetitionSpanSeconds(seconds);
        _regularTrackGenerator->setCriteria(_criteria);
        _waveTrackGenerator->setCriteria(_criteria);

        saveUserPreferences();

        Q_EMIT noRepetitionSpanChanged();
    }

    void Generator::upcomingTrackNotification(FileHash hash)
    {
        /* fetch user stats for this track that will soon enter our picture */
        uint id = _resolver->getID(hash);
        _history->scheduleUserStatsFetchingIfMissing(id, _criteria.user());
    }

    void Generator::queueEntryRemoved(quint32, quint32)
    {
        checkQueueRefillNeeded();
    }

    void Generator::queueRefillTimerAction()
    {
        _refillPending = false;

        if (!_enabled) return;

        //qDebug() << "Generator: checking if the queue needs refilling";

        int tracksToGenerate = 0;
        int queueLength = _queue->length();
        if (queueLength < desiredQueueLength)
        {
            tracksToGenerate = desiredQueueLength - queueLength;
        }

        if (tracksToGenerate <= 0)
            return;

        qDebug() << "Generator: need to refill the queue, need to find"
                 << tracksToGenerate << "tracks to add";

        auto tracks =
                _waveActive
                    ? _waveTrackGenerator->getTracks(tracksToGenerate)
                    : _regularTrackGenerator->getTracks(tracksToGenerate);

        if (tracks.size() >= tracksToGenerate)
        {
            resetRefillBackOff();
        }
        else if (tracks.size() == 0)
        {
            increaseRefillBackoff();
        }
        else /* some tracks generated, but not as many as we need */
        {
            setGentleRefillBackoff();
        }

        qDebug() << "Generator: got" << tracks.size() << "tracks to add to the queue";

        for (auto const& track : std::as_const(tracks))
        {
            _queue->enqueue(track);
        }

        checkQueueRefillNeeded();
    }

    void Generator::checkQueueRefillNeeded()
    {
        if (_refillPending)
            return;

        int tracksNeeded = desiredQueueLength - _queue->length();
        if (tracksNeeded <= 0)
            return;

        auto waitTimeMs = calculateRefillWaitTimeMilliseconds();

        _refillPending = true;
        QTimer::singleShot(waitTimeMs, this, &Generator::queueRefillTimerAction);
    }

    int Generator::calculateRefillWaitTimeMilliseconds()
    {
        return std::max(minimumRefillWaitTimeMilliseconds,
                        _refillBackoffMilliseconds);
    }

    void Generator::increaseRefillBackoff()
    {
        if (_refillBackoffMilliseconds < baselineRefillWaitTimeWithBackoffMilliseconds)
        {
            _refillBackoffMilliseconds = baselineRefillWaitTimeWithBackoffMilliseconds;
            return;
        }

        if (_refillBackoffMilliseconds < maximumRefillWaitTimeMilliseconds)
        {
            _refillBackoffMilliseconds *= 2;

            _refillBackoffMilliseconds =
                std::min(
                    _refillBackoffMilliseconds,
                    maximumRefillWaitTimeMilliseconds
                );
        }
    }

    void Generator::setGentleRefillBackoff()
    {
        _refillBackoffMilliseconds = fixedGentleRefillWaitTimeBackOff;
    }

    void Generator::resetRefillBackOff()
    {
        _refillBackoffMilliseconds = 0;
    }

    void Generator::setDesiredUpcomingCount()
    {
        int count = std::max(desiredQueueLength + expandCount, 3 * expandCount);

        _regularTrackGenerator->setDesiredUpcomingCount(count);
        _waveTrackGenerator->setDesiredUpcomingCount(count);
    }

    void Generator::loadAndApplyUserPreferences(quint32 user)
    {
        qDebug() << "Generator: loading preferences for user" << user;

        DynamicModeCriteria oldCriteria { _criteria };

        bool prefersDynamicModeEnabled = _enabled;
        _criteria.setUser(user);

        auto database = Database::getDatabaseForCurrentThread();
        if (database)
        {
            bool ok;
            auto preferences = database->getUserDynamicModePreferences(user, &ok);

            if (ok)
            {
                prefersDynamicModeEnabled = preferences.dynamicModeEnabled;
                _criteria.setNoRepetitionSpanSeconds(
                                     preferences.trackRepetitionAvoidanceIntervalSeconds);
            }
        }

        /* make sure to prefetch track stats for the new user */
        _randomTracksSource->resetUpcomingTrackNotifications();

        /* give us some time to fetch track stats for the new user */
        _regularTrackGenerator->freezeTemporarily();

        _repetitionChecker->setUserGeneratingFor(user);
        _repetitionChecker->setNoRepetitionSpanSeconds(
                                                     _criteria.noRepetitionSpanSeconds());
        _regularTrackGenerator->setCriteria(_criteria);
        _waveTrackGenerator->setCriteria(_criteria);

        if (oldCriteria.noRepetitionSpanSeconds() != _criteria.noRepetitionSpanSeconds())
            Q_EMIT noRepetitionSpanChanged();

        if (prefersDynamicModeEnabled)
            enable();
        else
            disable();
    }

    void Generator::saveUserPreferences()
    {
        qDebug() << "Generator: saving preferences for user" << _criteria.user();

        auto database = Database::getDatabaseForCurrentThread();
        if (!database)
            return; /* problem */

        DatabaseRecords::UserDynamicModePreferences preferences;
        preferences.dynamicModeEnabled = _enabled;
        preferences.trackRepetitionAvoidanceIntervalSeconds =
                                                      _criteria.noRepetitionSpanSeconds();

        database->setUserDynamicModePreferences(_criteria.user(), preferences);
    }

}
