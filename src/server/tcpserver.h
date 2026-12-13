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

#ifndef PMP_TCPSERVER_H
#define PMP_TCPSERVER_H

#include <QHostAddress>

QT_FORWARD_DECLARE_CLASS(QTcpServer)
QT_FORWARD_DECLARE_CLASS(QTimer)
QT_FORWARD_DECLARE_CLASS(QUdpSocket)

namespace PMP::Server
{
    class ClientConnectionFactory;
    class ServerInstance;

    class TcpServer : public QObject
    {
        Q_OBJECT
    public:
        TcpServer(QObject* parent,
                  ServerInstance* serverInstance,
                  ClientConnectionFactory* clientConnectionFactory);

        bool listen(const QHostAddress& address = QHostAddress::Any,
                    quint16 port = 0);

        QString errorString() const;

        quint16 port() const;

    private Q_SLOTS:
        void newConnectionReceived();
        void sendBroadcast();
        void readPendingDatagrams();

    private:
        ClientConnectionFactory* _clientConnectionFactory;
        QTcpServer* _server;
        QUdpSocket* _udpSocket;
        QTimer* _broadcastTimer;
        int _connectionCount { 0 };
    };
}
#endif
