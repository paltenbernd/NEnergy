// SPDX-FileCopyrightText: 2026 Peter Altenbernd <peter.altenbernd@h-da.de>
// SPDX-License-Identifier: GPL-3.0-or-later

#pragma once

#include "NotificationSettings.h"

#include <QString>

namespace NEnergy {

// Interface of a component that can show a desktop notification. The
// application uses a D-Bus implementation (org.freedesktop.Notifications),
// the unit tests use a recording fake.
class AbstractNotifier
{
public:
    // Virtual destructor for polymorphic ownership through smart pointers.
    virtual ~AbstractNotifier() = default;

    // Shows a notification; a newer notification of the same type may
    // replace an older one. Returns false if it could not be delivered.
    virtual bool notify(NotificationType type, const QString &title, const QString &body) = 0;

    // Returns true if the notification service is currently reachable.
    virtual bool isAvailable() const = 0;
};

} // namespace NEnergy
