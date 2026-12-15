// SPDX-FileCopyrightText: 2026 Peter Altenbernd <peter.altenbernd@h-da.de>
// SPDX-License-Identifier: GPL-3.0-or-later

#pragma once

#include "House.h"
#include "NotificationSettings.h"
#include "SimulationConfig.h"

#include <QByteArray>
#include <QJsonObject>
#include <QString>

#include <optional>

namespace NEnergy {

// A settings file of NEnergy (JSON): calculation parameters, houses with
// equipment, prices, solar system and grid membership, notification
// preferences and the simulated year. The user loads such a file at start-up
// and saves it on request or when leaving the application. The class only
// converts between the document and bytes, so a web build (WebAssembly) can
// read and write the bytes through the browser's file dialogs.
struct SettingsDocument {
    // Version of the JSON layout, stored as "formatVersion".
    static constexpr int FormatVersion = 1;

    SimulationConfig config;
    HouseList houses;
    NotificationSettings notifications;
    int year = 0;

    // Default settings: default parameters and houses (none in the grid),
    // default notifications and the given year.
    static SettingsDocument defaults(const HouseList &defaultHouses, int year);

    // Reads a settings file. Values are applied on top of the defaults:
    // missing or invalid values keep the default, unknown houses are ignored.
    // Returns nothing (and an error text) if the text is not a settings file
    // of NEnergy or has a newer format version.
    static std::optional<SettingsDocument> fromJson(const QByteArray &text, const HouseList &defaultHouses,
                                                    int defaultYear, QString *errorMessage = nullptr);

    // Returns the document as JSON object (with application, format and
    // program version).
    QJsonObject toJson() const;

    // Returns the document as indented UTF-8 JSON text.
    QByteArray toJsonText() const;

    // Compares the settings (not the meta data).
    bool operator==(const SettingsDocument &other) const;

    // Negation of operator==.
    bool operator!=(const SettingsDocument &other) const;
};

} // namespace NEnergy
