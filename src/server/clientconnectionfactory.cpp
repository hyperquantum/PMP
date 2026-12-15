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

#include "clientconnectionfactory.h"

#include "clientconnection.h"
#include "serverinterface.h"

namespace PMP::Server
{
    ClientConnectionFactory::ClientConnectionFactory(
            ServerSettings* serverSettings,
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
            DelayedStart* delayedStart
        )
      : _settings(serverSettings),
        _serverInstance(serverInstance),
        _player(player),
        _generator(generator),
        _history(history),
        _hashIdRegistrar(hashIdRegistrar),
        _hashRelations(hashRelations),
        _users(users),
        _collectionMonitor(collectionMonitor),
        _serverHealthMonitor(serverHealthMonitor),
        _scrobbling(scrobbling),
        _delayedStart(delayedStart)
    {
        //
    }

    ClientConnection* ClientConnectionFactory::createClientConnection(
        QTcpSocket* connection)
    {
        auto serverInterface =
            new ServerInterface(
                _settings,
                _serverInstance,
                _player,
                _generator,
                _history,
                _hashIdRegistrar,
                _hashRelations,
                _users,
                _delayedStart,
                _scrobbling
            );

        auto clientConnection =
            new ClientConnection(
                connection,
                serverInterface,
                _player,
                _users,
                _collectionMonitor,
                _serverHealthMonitor,
                _scrobbling
            );

        return clientConnection;
    }
}
