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

#include "tcpserver.h"

#include "common/networkutil.h"

#include "clientconnection.h"
#include "clientconnectionfactory.h"
#include "serverinstance.h"

#include <QByteArray>
#include <QTcpServer>
#include <QTcpSocket>
#include <QtDebug>
#include <QTimer>
#include <QUdpSocket>

#define QT_USE_QSTRINGBUILDER

namespace PMP::Server
{
    TcpServer::TcpServer(QObject* parent,
                         ServerInstance* serverInstance,
                         ClientConnectionFactory* clientConnectionFactory)
      : QObject(parent),
        _clientConnectionFactory(clientConnectionFactory),
        _server(new QTcpServer(this)),
        _udpSocket(new QUdpSocket(this)),
        _broadcastTimer(new QTimer(this))
    {
        connect(serverInstance, &ServerInstance::shuttingDown,
                this,
                [this]() { _broadcastTimer->stop(); });

        connect(
            _server, &QTcpServer::newConnection,
            this, &TcpServer::newConnectionReceived
        );

        connect(_udpSocket, &QUdpSocket::readyRead,
                this, &TcpServer::readPendingDatagrams);

        connect(_broadcastTimer, &QTimer::timeout, this, &TcpServer::sendBroadcast);
    }

    bool TcpServer::listen(const QHostAddress& address, quint16 port)
    {
        if (!_server->listen(address, port))
            return false;

        bool bound =
            _udpSocket->bind(
                23432, QAbstractSocket::ShareAddress | QAbstractSocket::ReuseAddressHint
            );
        if (!bound)
        {
            qWarning() << "UdpSocket bind failed; cannot listen for probes";
        }

        sendBroadcast();
        //_broadcastTimer->start(5000);

        return true;
    }

    QString TcpServer::errorString() const
    {
        return _server->errorString();
    }

    quint16 TcpServer::port() const
    {
        return _server->serverPort();
    }

    void TcpServer::newConnectionReceived()
    {
        QTcpSocket* tcpConnection = _server->nextPendingConnection();

        auto clientConnection =
            _clientConnectionFactory->createClientConnection(tcpConnection);

        _connectionCount++;
        qDebug() << "created new client connection, connection count is now"
                 << _connectionCount;

        connect(
            clientConnection, &ClientConnection::destroyed,
            this,
            [this]()
            {
                _connectionCount--;

                qDebug() << "client connection was destroyed; connection count is now"
                         << _connectionCount;
            }
        );

        clientConnection->setParent(this);
    }

    void TcpServer::sendBroadcast()
    {
        QByteArray datagram = "PMPSERVERANNOUNCEv01 ";
        NetworkUtil::append2Bytes(datagram, port());

        _udpSocket->writeDatagram(datagram, QHostAddress::Broadcast, 23433);
        _udpSocket->flush();
    }

    void TcpServer::readPendingDatagrams()
    {
        while (_udpSocket->hasPendingDatagrams())
        {
            QByteArray datagram;
            datagram.resize(_udpSocket->pendingDatagramSize());
            QHostAddress sender;
            quint16 senderPort;

            _udpSocket->readDatagram(
                datagram.data(), datagram.size(), &sender, &senderPort
            );

            if (datagram.size() < 11 || !datagram.startsWith("PMPPROBEv01"))
                continue;

            qDebug() << "received probe from client port" << senderPort;

            sendBroadcast();
        }
    }
}
