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

#ifndef PMP_CONNECTIONWIDGET_H
#define PMP_CONNECTIONWIDGET_H

#include <QHostAddress>
#include <QUuid>
#include <QWidget>

namespace Ui
{
    class ConnectionWidget;
}

namespace PMP::Client
{
    class ServerDiscoverer;
}

namespace PMP
{
    class ConnectionWidget : public QWidget
    {
        Q_OBJECT
    public:
        explicit ConnectionWidget(QWidget* parent = 0);
        ~ConnectionWidget();

    public Q_SLOTS:
        void reenableFields();

    Q_SIGNALS:
        void doConnect(QString server, uint port);

    private Q_SLOTS:
        void foundServer(QHostAddress address, quint16 port, QUuid id, QString name);
        void connectClicked();
        void enableDisableWidgets();

    private:
        Ui::ConnectionWidget* _ui;
        Client::ServerDiscoverer* _discoverer { nullptr };
        bool _connecting { false };
    };
}
#endif
