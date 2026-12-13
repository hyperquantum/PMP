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

#include "serverinstance.h"

#include "serversettings.h"

#include <QHostInfo>
#include <QRandomGenerator>
#include <QTimer>

namespace PMP::Server
{
    ServerInstance::ServerInstance(QObject* parent,
                                   ServerSettings* serverSettings)
      : QObject(parent),
        _settings(serverSettings),
        _uuid(QUuid::createUuid())
    {
        determineCaption();
        connect(
            _settings, &ServerSettings::serverCaptionChanged,
            this, [this]() { determineCaption(); }
        );

        auto fixedServerPassword = serverSettings->fixedServerPassword();
        if (!fixedServerPassword.isEmpty())
        {
            _serverPassword = fixedServerPassword;
        }
        else
        {
            _serverPassword = generateServerPassword();
        }

        auto* serverClockTimePulseTimer = new QTimer(this);
        connect(
            serverClockTimePulseTimer, &QTimer::timeout,
            this, &ServerInstance::serverClockTimeSendingPulse
        );
        serverClockTimePulseTimer->start(60 * 60 * 1000); /* hourly */
    }

    void ServerInstance::shutdown()
    {
        Q_EMIT shuttingDown();
    }

    void ServerInstance::determineCaption()
    {
        QString caption = _settings->serverCaption();

        if (caption.isEmpty())
        {
            caption = QHostInfo::localHostName();
        }

        if (caption == _caption)
            return; /* no change */

        _caption = caption;
        Q_EMIT captionChanged();
    }

    QString ServerInstance::generateServerPassword()
    {
        const QString chars =
            "ABCDEFGHJKLMNPQRSTUVWXYZabcdefghijkmnpqrstuvwxyz123456789!@#%&*()+=:<>?/-";

        const int passwordLength = 8;
        const int consecutiveCharsDistance = 10;

        auto* randomGenerator = QRandomGenerator::global();

        QString serverPassword;
        serverPassword.reserve(passwordLength);
        int prevIndex = -consecutiveCharsDistance;
        for (int i = 0; i < passwordLength; ++i)
        {
            int index;
            do
            {
                index = randomGenerator->bounded(chars.length());
            }
            while (qAbs(index - prevIndex) < consecutiveCharsDistance);

            prevIndex = index;
            serverPassword += chars[index];
        }

        return serverPassword;
    }
}
