// SPDX-FileCopyrightText: 2026 Peter Altenbernd <peter.altenbernd@h-da.de>
// SPDX-License-Identifier: GPL-3.0-or-later

#pragma once

namespace NEnergy {

// The kinds of desktop notifications NEnergy can send.
enum class NotificationType {
    SimulationFinished, // the simulated year was played to the end
    PriceThreshold,     // the buyer grid price crossed the configured threshold
    NetFlowFlip,        // the neighbourhood switched between surplus and deficit
    SettingsChanged,    // houses or calculation parameters were changed
    Test                // manually triggered test notification
};

// User preferences for desktop notifications.
struct NotificationSettings {
    bool enabled = true;
    bool simulationFinished = true;
    bool priceThreshold = true;
    double priceThresholdValue = 0.25; // €/kWh, compared with the buyer price
    bool netFlowFlip = false;
    bool settingsChanged = true;

    // Returns true if notifications of the given type may be sent. The test
    // notification is always allowed, so the user can check the setup.
    bool allows(NotificationType type) const
    {
        if (type == NotificationType::Test) {
            return true;
        }
        if (!enabled) {
            return false;
        }
        switch (type) {
        case NotificationType::SimulationFinished: return simulationFinished;
        case NotificationType::PriceThreshold: return priceThreshold;
        case NotificationType::NetFlowFlip: return netFlowFlip;
        case NotificationType::SettingsChanged: return settingsChanged;
        case NotificationType::Test: return true;
        }
        return false;
    }

    // Compares all preferences for equality.
    bool operator==(const NotificationSettings &other) const
    {
        return enabled == other.enabled && simulationFinished == other.simulationFinished
               && priceThreshold == other.priceThreshold && priceThresholdValue == other.priceThresholdValue
               && netFlowFlip == other.netFlowFlip && settingsChanged == other.settingsChanged;
    }

    // Compares all preferences for inequality.
    bool operator!=(const NotificationSettings &other) const
    {
        return !(*this == other);
    }
};

} // namespace NEnergy
