// SPDX-FileCopyrightText: 2026 Peter Altenbernd <peter.altenbernd@h-da.de>
// SPDX-License-Identifier: GPL-3.0-or-later

#pragma once

#include "NotificationSettings.h"

#include <QtGlobal>

#include <array>
#include <vector>

namespace NEnergy {

// The neighbourhood state of one displayed day, as far as notifications are concerned.
struct DayState {
    int day = 0;
    int year = 0; // simulated year, 0 if unknown
    bool validGrid = false;
    double buyerPrice = -1.0;
    double netFlow = 0.0;
};

// A notification-worthy event detected between two days.
struct NotificationEvent {
    NotificationType type = NotificationType::Test;
    bool rising = false; // price above threshold / net flow became a surplus
    double value = 0.0;  // the new price or net flow
};

// Decides when notifications are due. It contains no Qt objects and is
// therefore easy to unit test.
class NotificationPolicy
{
public:
    // Default minimum time between two notifications of the same type.
    static constexpr qint64 DefaultCooldownMs = 4000;

    // Creates a policy for the given preferences.
    explicit NotificationPolicy(NotificationSettings settings = NotificationSettings{});

    // Replaces the preferences.
    void setSettings(const NotificationSettings &settings);

    // Returns the preferences.
    const NotificationSettings &settings() const;

    // Changes the minimum time between two notifications of the same type.
    void setCooldownMs(qint64 cooldownMs);

    // Compares two consecutive days (day, day+1 or 365 -> 1) and returns the
    // threshold crossings and net flow flips that are enabled.
    std::vector<NotificationEvent> evaluateDayChange(const DayState &previous, const DayState &current) const;

    // Returns true if a notification of the type is enabled and the cooldown
    // has expired; if so, the time is remembered as the last notification.
    bool acquire(NotificationType type, qint64 nowMs);

    // Returns true if two days are neighbours in playback order.
    static bool areConsecutive(int previousDay, int currentDay);

private:
    NotificationSettings m_settings;
    qint64 m_cooldownMs = DefaultCooldownMs;
    std::array<qint64, 5> m_lastSent{{-1, -1, -1, -1, -1}};
};

} // namespace NEnergy
