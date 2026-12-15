// SPDX-FileCopyrightText: 2026 Peter Altenbernd <peter.altenbernd@h-da.de>
// SPDX-License-Identifier: GPL-3.0-or-later

#include "DBusNotifier.h"

#include "AppInfo.h"

#include <QDBusConnection>
#include <QDBusConnectionInterface>
#include <QDBusReply>
#include <QFileInfo>
#include <QVariantMap>

namespace NEnergy {

namespace {

const QString ServiceName = QStringLiteral("org.freedesktop.Notifications");

} // namespace

// Creates the D-Bus proxy object.
DBusNotifier::DBusNotifier()
    : m_interface(std::make_unique<QDBusInterface>(ServiceName, QStringLiteral("/org/freedesktop/Notifications"),
                                                   ServiceName, QDBusConnection::sessionBus()))
{
}

// Calls Notify(app_name, replaces_id, app_icon, summary, body, actions, hints, timeout).
bool DBusNotifier::notify(NotificationType type, const QString &title, const QString &body)
{
    if (!isAvailable()) {
        return false;
    }
    const std::size_t index = static_cast<std::size_t>(type);
    const QString icon = QFileInfo::exists(AppInfo::installedIconPath()) ? AppInfo::installedIconPath()
                                                                        : QStringLiteral("nenergy");
    QVariantMap hints;
    hints.insert(QStringLiteral("desktop-entry"), AppInfo::desktopFileId());
    hints.insert(QStringLiteral("urgency"), QVariant::fromValue(static_cast<uchar>(1)));
    hints.insert(QStringLiteral("category"), QStringLiteral("x-nenergy.simulation"));
    const QDBusReply<uint> reply = m_interface->call(QStringLiteral("Notify"), AppInfo::name(), m_lastIds[index], icon,
                                                     title, body, QStringList(), hints, -1);
    if (!reply.isValid()) {
        return false;
    }
    m_lastIds[index] = reply.value();
    return true;
}

// The service must be registered on the session bus.
bool DBusNotifier::isAvailable() const
{
    const QDBusConnection bus = QDBusConnection::sessionBus();
    if (!bus.isConnected() || !bus.interface()) {
        return false;
    }
    return bus.interface()->isServiceRegistered(ServiceName).value();
}

} // namespace NEnergy
