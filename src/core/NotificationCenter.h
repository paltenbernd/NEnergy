// SPDX-FileCopyrightText: 2026 Peter Altenbernd <peter.altenbernd@h-da.de>
// SPDX-License-Identifier: GPL-3.0-or-later

#pragma once

#include "AbstractNotifier.h"
#include "NotificationPolicy.h"

#include <QObject>
#include <QString>

#include <memory>
#include <optional>

namespace NEnergy {

// Turns simulation events into localized desktop notifications. It applies
// the user's preferences (via NotificationPolicy) and hands the texts to an
// AbstractNotifier.
class NotificationCenter : public QObject
{
    Q_OBJECT

public:
    // Creates the center for the given notifier backend.
    explicit NotificationCenter(std::shared_ptr<AbstractNotifier> notifier);

    // Replaces the notification preferences.
    void setSettings(const NotificationSettings &settings);

    // Returns the notification preferences.
    NotificationSettings settings() const;

    // Changes the minimum time between two notifications of the same type.
    void setCooldownMs(qint64 cooldownMs);

    // Returns true if the notifier backend is reachable.
    bool isAvailable() const;

public Q_SLOTS:
    // Must be called for every displayed day; detects threshold crossings
    // and net flow flips between consecutive days.
    void dayDisplayed(const NEnergy::DayState &state);

    // Forgets the previously displayed day (e.g. after the simulation was
    // recomputed), so that the next day is not compared with stale data.
    void resetDayTracking();

    // Reports that the simulated year has been played to the end.
    void yearCompleted(int year, double averageBuyerPrice, bool validGrid);

    // Reports a change of houses or calculation parameters.
    void settingsChanged(const QString &description);

    // Sends a test notification regardless of the type preferences.
    void sendTestNotification();

Q_SIGNALS:
    // Emitted after a notification has been handed to the desktop.
    void notificationShown(const QString &title, const QString &body);

    // Emitted if the desktop notification service is not available; the
    // application shows the text in its status bar instead.
    void notificationFailed(const QString &title, const QString &body);

private:
    // Applies policy and cooldown and forwards the texts to the notifier.
    void send(NotificationType type, const QString &title, const QString &body);

    std::shared_ptr<AbstractNotifier> m_notifier;
    NotificationPolicy m_policy;
    std::optional<DayState> m_previousDay;
};

} // namespace NEnergy
