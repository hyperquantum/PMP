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

#include "dynamictrackgenerator.h"

#include "common/audiodata.h"
#include "common/util.h"

#include "history.h"
#include "randomtrackssource.h"

#include <QDateTime>
#include <QTimer>

#include <utility>

namespace PMP::Server
{
    namespace
    {
        static const int selectionFilterTakeCount = 12;
        static const int selectionFilterKeepCount = 6;

        static const int temporaryFreezeTimeMilliseconds = 250;

        static const int minimumRefillWaitTimeMilliseconds = 40;
        static const int baselineRefillBackoffMilliseconds = 60;
        static const int maximumRefillBackoffMilliseconds = 60 * 1000; /* 1 minute */
    }

    DynamicTrackGenerator::DynamicTrackGenerator(QObject* parent,
                                                 RandomTracksSource* source,
                                                 Resolver* resolver, History* history,
                                                TrackRepetitionChecker* repetitionChecker)
     : TrackGeneratorBase(parent, source, resolver, history, repetitionChecker)
    {
        //
    }

    QVector<FileHash> DynamicTrackGenerator::getTracks(int count)
    {
        QVector<FileHash> tracks;
        tracks.reserve(count);

        while (tracks.size() < count && !_upcoming.isEmpty())
        {
            auto track = _upcoming.dequeue();

            bool trackIsSuitable =
                    satisfiesFilters(*track) && satisfiesNonRepetition(*track);

            if (trackIsSuitable)
                tracks.append(track->hash());
        }

        checkIfRefillNeeded();

        qDebug() << "DynamicTrackGenerator: returning" << tracks.size() << "tracks";
        return tracks;
    }

    void DynamicTrackGenerator::enable()
    {
        if (_enabled) return;

        _enabled = true;

        resetRefillBackOff();

        checkIfRefillNeeded();
    }

    void DynamicTrackGenerator::disable()
    {
        if (!_enabled) return;

        _enabled = false;
    }

    void DynamicTrackGenerator::freezeTemporarily()
    {
        if (_temporaryFreeze)
            return; // already frozen

        qDebug() << "DynamicTrackGenerator: track generator freezing";
        _temporaryFreeze = true;

        QTimer::singleShot(
            temporaryFreezeTimeMilliseconds, this,
            [this]()
            {
                qDebug() << "DynamicTrackGenerator: track generator no longer frozen";
                _temporaryFreeze = false;
                checkIfRefillNeeded();
            }
        );
    }

    void DynamicTrackGenerator::onTracksSourceExhausted()
    {
        qDebug() << "DynamicTrackGenerator: tracks source exhausted";

        increaseRefillBackoff();
    }

    void DynamicTrackGenerator::upcomingRefillTimerAction()
    {
        _refillPending = false;

        if (_temporaryFreeze)
            return; // we'll be back later

        if (_upcoming.size() >= desiredUpcomingCount())
            return;

        int attempts = 3;
        int added = 0;

        do
        {
            attempts--;

            auto tracks =
                    takeFromSourceAndApplyBasicFilter(selectionFilterTakeCount,
                                                      selectionFilterTakeCount * 2,
                                                      true);

            if (tracks.size() == 0)
                continue; // have to try again

            tracks =
                    applySelectionFilter(tracks, selectionFilterKeepCount,
                                         [this](auto& a, auto& b)
                                         {
                                             return selectionFilterCompare(a, b);
                                         });
            for (auto const& track : std::as_const(tracks))
            {
                _upcoming.append(track);
                added++;
            }
        } while (attempts > 0 && _upcoming.size() < desiredUpcomingCount());

        qDebug() << "DynamicTrackGenerator: upcoming track list: "
                    "count=" << _upcoming.size() << "; added=" << added;

        /* maybe we're not done yet */
        checkIfRefillNeeded();
    }

    void DynamicTrackGenerator::criteriaChanged()
    {
        auto oldUpcomingSize = _upcoming.size();

        applyBasicFilterToQueue(_upcoming, desiredUpcomingCount());

        auto newUpcomingSize = _upcoming.size();

        qDebug() << "DynamicTrackGenerator: dynamic mode criteria changed; removed"
                 << (oldUpcomingSize - newUpcomingSize)
                 << "tracks from the upcoming list,"
                 << newUpcomingSize << "tracks are remaining";

        resetRefillBackOff();
        checkIfRefillNeeded();
    }

    void DynamicTrackGenerator::desiredUpcomingCountChanged()
    {
        _upcoming.reserve(desiredUpcomingCount());

        checkIfRefillNeeded();
    }

    void DynamicTrackGenerator::checkIfRefillNeeded()
    {
        if (!_enabled || _refillPending)
            return;

        if (desiredUpcomingCount() <= _upcoming.size())
            return;

        auto waitTimeMs = calculateRefillWaitTimeMilliseconds();

        _refillPending = true;
        QTimer::singleShot(waitTimeMs, this,
                           &DynamicTrackGenerator::upcomingRefillTimerAction);
    }

    int DynamicTrackGenerator::calculateRefillWaitTimeMilliseconds()
    {
        return minimumRefillWaitTimeMilliseconds + _refillBackoffMilliseconds;
    }

    void DynamicTrackGenerator::increaseRefillBackoff()
    {
        if (_refillBackoffMilliseconds < baselineRefillBackoffMilliseconds)
        {
            _refillBackoffMilliseconds = baselineRefillBackoffMilliseconds;
            return;
        }

        if (_refillBackoffMilliseconds < maximumRefillBackoffMilliseconds)
        {
            _refillBackoffMilliseconds *= 2;

            _refillBackoffMilliseconds =
                std::min(
                    _refillBackoffMilliseconds,
                    maximumRefillBackoffMilliseconds
                );
        }
    }

    void DynamicTrackGenerator::resetRefillBackOff()
    {
        _refillBackoffMilliseconds = 0;
    }

    int DynamicTrackGenerator::selectionFilterCompare(const Candidate& t1,
                                                      const Candidate& t2)
    {
        auto user = criteria().user();
        auto maybeUserStats1 = history().getUserStats(t1.id(), user);
        auto maybeUserStats2 = history().getUserStats(t2.id(), user);

        if (maybeUserStats1.isNull() || maybeUserStats2.isNull())
        {
            if (maybeUserStats1.hasValue())
                return 1; // 1 is better
            else if (maybeUserStats2.hasValue())
                return -1; // 2 is better
            else
                return 0; // equally bad
        }

        auto userStats1 = maybeUserStats1.value();
        auto userStats2 = maybeUserStats2.value();

        int permillage1 = userStats1.getScoreOr(t1.randomPermillageNumber());
        int permillage2 = userStats2.getScoreOr(t2.randomPermillageNumber());

        if (permillage1 < permillage2) return -1; // 2 is better
        if (permillage1 > permillage2) return 1; // 1 is better

        QDateTime lastHeard1 = userStats1.lastHeard();
        QDateTime lastHeard2 = userStats2.lastHeard();

        if (lastHeard1.isValid() && lastHeard2.isValid())
        {
            if (lastHeard1 < lastHeard2) return 1; // 1 is better
            if (lastHeard1 > lastHeard2) return -1; // 2 is better
        }
        else if (lastHeard1.isValid())
        {
            return -1; // 2 is better
        }
        else if (lastHeard2.isValid())
        {
            return 1; // 1 is better
        }

        // fallback: compare ID's
        return Util::compare(t1.id(), t2.id());
    }

    bool DynamicTrackGenerator::satisfiesFilters(Candidate& candidate)
    {
        if (!satisfiesBasicFilter(candidate))
            return false;

        // is score within tolerance?
        uint id = candidate.id();
        auto maybeUserStats = history().getUserStats(id, criteria().user());

        if (maybeUserStats.isNull())
            return false;

        auto userStats = maybeUserStats.value();

        auto scoreThreshold = candidate.randomPermillageNumber() - 100;
        if (userStats.scoreIsLessThanXPermille(scoreThreshold))
        {
            qDebug() << "DynamicTrackGenerator: rejecting candidate" << id
                     << "because it has score" << userStats.score()
                     << "(threshhold:" << scoreThreshold << ")";
            return false;
        }

        return true;
    }

    bool DynamicTrackGenerator::satisfiesBasicFilter(Candidate const& candidate)
    {
        // is it a real track, not a short sound file?
        if (candidate.lengthIsLessThanXSeconds(15))
            return false;

        // are track stats available?
        uint id = candidate.id();
        auto userStats = history().getUserStats(id, criteria().user());
        if (userStats.isNull())
        {
            qDebug() << "DynamicTrackGenerator: rejecting candidate" << id
                     << "because we don't have its user data yet";
            return false;
        }

        if (userStats.value().scoreIsLessThanXPercent(30))
        {
            /* reject candidates with a very low score */
            return false;
        }

        return true;
    }
}
