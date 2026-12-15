/*
    Copyright (C) 2026, Kevin André <hyperquantum@gmail.com>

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

#ifndef PMP_SERVER_CLIENTCONNECTIONFACTORY_H
#define PMP_SERVER_CLIENTCONNECTIONFACTORY_H

#include <QtGlobal> // for QT_FORWARD_DECLARE_CLASS

QT_FORWARD_DECLARE_CLASS(QTcpSocket)

namespace PMP::Server
{
    class ClientConnection;
    class CollectionMonitor;
    class DelayedStart;
    class Generator;
    class HashIdRegistrar;
    class HashRelations;
    class History;
    class Player;
    class Scrobbling;
    class ServerHealthMonitor;
    class ServerInstance;
    class ServerInterface;
    class ServerSettings;
    class Users;

    class ClientConnectionFactory
    {
    public:
        ClientConnectionFactory(ServerSettings* serverSettings,
                                ServerInstance* serverInstance,
                                Player* player,
                                Generator* generator,
                                History* history,
                                HashIdRegistrar* hashIdRegistrar,
                                HashRelations* hashRelations,
                                Users* users,
                                CollectionMonitor* collectionMonitor,
                                ServerHealthMonitor* serverHealthMonitor,
                                Scrobbling* scrobbling,
                                DelayedStart* delayedStart);

        ClientConnection* createClientConnection(QTcpSocket* connection);

    private:
        ServerSettings* _settings;
        ServerInstance* _serverInstance;
        Player* _player;
        Generator* _generator;
        History* _history;
        HashIdRegistrar* _hashIdRegistrar;
        HashRelations* _hashRelations;
        Users* _users;
        CollectionMonitor* _collectionMonitor;
        ServerHealthMonitor* _serverHealthMonitor;
        Scrobbling* _scrobbling;
        DelayedStart* _delayedStart;
    };
}
#endif
