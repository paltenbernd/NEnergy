// SPDX-FileCopyrightText: 2026 Peter Altenbernd <peter.altenbernd@h-da.de>
// SPDX-License-Identifier: GPL-3.0-or-later

#include "NotificationPolicy.h"

namespace NEnergy {

// Stores the preferences.
NotificationPolicy::NotificationPolicy(NotificationSettings settings)
    : m_settings(settings)
{
}

// Replaces the preferences.
void NotificationPolicy::setSettings(const NotificationSettings &settings)
{
    m_settings = settings;
}

// Returns the preferences.
const NotificationSettings &NotificationPolicy::settings() const
{
    return m_settings;
}

// Sets the cooldown; negative values are treated as zero.
void NotificationPolicy::setCooldownMs(qint64 cooldownMs)
{
    m_cooldownMs = cooldownMs < 0 ? 0 : cooldownMs;
}

// Detects a crossing of the price threshold and a change of the sign of the
// net flow. Only valid grids and consecutive days are considered, so manual
// jumps on the time line do not trigger notifications.
std::vector<NotificationEvent> NotificationPolicy::evaluateDayChange(const DayState &previous,
                                                                     const DayState &current) const
{
    std::vector<NotificationEvent> events;
    if (!areConsecutive(previous.day, current.day) || !previous.validGrid || !current.validGrid) {
        return events;
    }
    if (m_settings.allows(NotificationType::PriceThreshold) && previous.buyerPrice >= 0.0
        && current.buyerPrice >= 0.0) {
        const double threshold = m_settings.priceThresholdValue;
        const bool wasAbove = previous.buyerPrice > threshold;
        const bool isAbove = current.buyerPrice > threshold;
        if (wasAbove != isAbove) {
            events.push_back({NotificationType::PriceThreshold, isAbove, current.buyerPrice});
        }
    }
    if (m_settings.allows(NotificationType::NetFlowFlip)) {
        const bool wasSurplus = previous.netFlow >= 0.0;
        const bool isSurplus = current.netFlow >= 0.0;
        if (wasSurplus != isSurplus) {
            events.push_back({NotificationType::NetFlowFlip, isSurplus, current.netFlow});
        }
    }
    return events;
}

// Applies the preferences and the per-type cooldown.
bool NotificationPolicy::acquire(NotificationType type, qint64 nowMs)
{
    if (!m_settings.allows(type)) {
        return false;
    }
    const std::size_t index = static_cast<std::size_t>(type);
    const qint64 last = m_lastSent[index];
    if (type != NotificationType::Test && last >= 0 && nowMs - last < m_cooldownMs) {
        return false;
    }
    m_lastSent[index] = nowMs;
    return true;
}

// day + 1 follows day; day 1 follows day 365 (the time line wraps around).
bool NotificationPolicy::areConsecutive(int previousDay, int currentDay)
{
    return currentDay == previousDay + 1 || (previousDay == 365 && currentDay == 1);
}

} // namespace NEnergy
