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

#ifndef PMP_SERVER_SERVERINSTANCE_H
#define PMP_SERVER_SERVERINSTANCE_H

#include <QObject>
#include <QString>
#include <QUuid>

namespace PMP::Server
{
    class ServerSettings;

    class ServerInstance : public QObject
    {
        Q_OBJECT
    public:
        ServerInstance(QObject* parent, ServerSettings* serverSettings);

        /*! unique server instance ID; not to be confused with the unique ID of the database */
        QUuid uuid() const { return _uuid; }

        QString caption() const { return _caption; }

        QString serverPassword() const { return _serverPassword; }

    public Q_SLOTS:
        void shutdown();

    Q_SIGNALS:
        void captionChanged();
        void serverClockTimeSendingPulse();
        void shuttingDown();

    private:
        void determineCaption();
        static QString generateServerPassword();

        ServerSettings* _settings;
        QUuid _uuid;
        QString _caption;
        QString _serverPassword;
    };
}
#endif
