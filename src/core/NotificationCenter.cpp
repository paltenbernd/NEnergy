// SPDX-FileCopyrightText: 2026 Peter Altenbernd <peter.altenbernd@h-da.de>
// SPDX-License-Identifier: GPL-3.0-or-later

#include "NotificationCenter.h"

#include "Formatting.h"

#include <QDateTime>

namespace NEnergy {

// Keeps the notifier; preferences start with their defaults.
NotificationCenter::NotificationCenter(std::shared_ptr<AbstractNotifier> notifier)
    : m_notifier(std::move(notifier))
{
}

// Forwards the preferences to the policy.
void NotificationCenter::setSettings(const NotificationSettings &settings)
{
    m_policy.setSettings(settings);
}

// Returns the current preferences.
NotificationSettings NotificationCenter::settings() const
{
    return m_policy.settings();
}

// Forwards the cooldown to the policy.
void NotificationCenter::setCooldownMs(qint64 cooldownMs)
{
    m_policy.setCooldownMs(cooldownMs);
}

// Asks the backend whether it can deliver notifications.
bool NotificationCenter::isAvailable() const
{
    return m_notifier && m_notifier->isAvailable();
}

// Compares the new day with the previous one and notifies about changes.
void NotificationCenter::dayDisplayed(const DayState &state)
{
    if (m_previousDay.has_value()) {
        const std::vector<NotificationEvent> events = m_policy.evaluateDayChange(*m_previousDay, state);
        const QString day =
            state.year > 0 ? Formatting::dayLabel(state.day, state.year) : Formatting::dayLabel(state.day);
        for (const NotificationEvent &event : events) {
            if (event.type == NotificationType::PriceThreshold) {
                const QString price = Formatting::number(event.value, 2);
                const QString threshold = Formatting::number(m_policy.settings().priceThresholdValue, 2);
                if (event.rising) {
                    send(event.type, tr("Grid price above threshold"),
                         tr("On %1 the buyer price rose to %2 €/kWh (threshold: %3 €/kWh).")
                             .arg(day, price, threshold));
                } else {
                    send(event.type, tr("Grid price below threshold"),
                         tr("On %1 the buyer price fell to %2 €/kWh (threshold: %3 €/kWh).")
                             .arg(day, price, threshold));
                }
            } else if (event.type == NotificationType::NetFlowFlip) {
                const QString netFlow = Formatting::number(event.value, 1);
                if (event.rising) {
                    send(event.type, tr("Neighbourhood has a surplus"),
                         tr("On %1 the neighbourhood generates more than it consumes (net flow %2 kWh).")
                             .arg(day, netFlow));
                } else {
                    send(event.type, tr("Neighbourhood has a deficit"),
                         tr("On %1 the neighbourhood consumes more than it generates (net flow %2 kWh).")
                             .arg(day, netFlow));
                }
            }
        }
    }
    m_previousDay = state;
}

// Drops the remembered day.
void NotificationCenter::resetDayTracking()
{
    m_previousDay.reset();
}

// Notifies that the playback reached the end of the year.
void NotificationCenter::yearCompleted(int year, double averageBuyerPrice, bool validGrid)
{
    QString body;
    if (validGrid && averageBuyerPrice >= 0.0) {
        body = tr("The simulated year %1 is complete. Average buyer price in the grid: %2 €/kWh.")
                   .arg(QString::number(year), Formatting::number(averageBuyerPrice, 2));
    } else {
        body = tr("The simulated year %1 is complete.").arg(year);
    }
    send(NotificationType::SimulationFinished, tr("Simulation finished"), body);
}

// Notifies about changed houses or parameters.
void NotificationCenter::settingsChanged(const QString &description)
{
    send(NotificationType::SettingsChanged, tr("Settings changed"), description);
}

// Sends the test notification.
void NotificationCenter::sendTestNotification()
{
    send(NotificationType::Test, tr("Test notification"), tr("Notifications from NEnergy are working."));
}

// Checks preferences and cooldown, then delivers the notification.
void NotificationCenter::send(NotificationType type, const QString &title, const QString &body)
{
    if (!m_policy.acquire(type, QDateTime::currentMSecsSinceEpoch())) {
        return;
    }
    if (m_notifier && m_notifier->notify(type, title, body)) {
        Q_EMIT notificationShown(title, body);
    } else {
        Q_EMIT notificationFailed(title, body);
    }
}

} // namespace NEnergy
