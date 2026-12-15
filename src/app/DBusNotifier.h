// SPDX-FileCopyrightText: 2026 Peter Altenbernd <peter.altenbernd@h-da.de>
// SPDX-License-Identifier: GPL-3.0-or-later

#pragma once

#include "AbstractNotifier.h"

#include <QDBusInterface>

#include <array>
#include <memory>

namespace NEnergy {

// Sends desktop notifications via the freedesktop.org notification
// specification (org.freedesktop.Notifications on the session bus), which
// is implemented by KDE Plasma, GNOME and most other desktops. The
// "desktop-entry" hint links the notifications to NEnergy, so Plasma lists
// them in its per-application notification settings.
class DBusNotifier : public AbstractNotifier
{
public:
    // Connects to the notification service of the session bus.
    DBusNotifier();

    // Shows the notification; a newer notification of the same type
    // replaces the previous one instead of piling up.
    bool notify(NotificationType type, const QString &title, const QString &body) override;

    // Returns true if the service is registered on the session bus.
    bool isAvailable() const override;

private:
    std::unique_ptr<QDBusInterface> m_interface;
    std::array<uint, 5> m_lastIds{};
};

} // namespace NEnergy
