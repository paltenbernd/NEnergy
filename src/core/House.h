// SPDX-FileCopyrightText: 2026 Peter Altenbernd <peter.altenbernd@h-da.de>
// SPDX-License-Identifier: GPL-3.0-or-later

#pragma once

#include "SimulationConfig.h"
#include "SolarOrientation.h"

#include <QByteArray>
#include <QJsonObject>
#include <QString>

#include <optional>
#include <vector>

namespace NEnergy {

// One household of the neighbourhood (a row of the "houses" table).
struct House {
    QString id;
    bool hasSolar = false;
    int persons = 0;
    bool hasHeatPump = false;
    int evCount = 0;
    bool partOfGrid = false;
    // Price this household pays its external provider (€/kWh). Empty: the
    // global default "Avg. Provider Price" of the calculation settings.
    std::optional<double> providerPrice;
    // EEG feed-in tariff of this household's solar system (€/kWh), paid for
    // surplus energy that the neighbourhood does not buy. Empty: the global
    // "Feed-in Tariff (EEG)" of the calculation settings. Energy sold to the
    // neighbourhood is always paid with the global grid seller price.
    std::optional<double> feedInTariff;
    // Peak power of this house's solar system (kWp). Empty: the global
    // "Default Peak Power" of the calculation settings.
    std::optional<double> peakPower;
    // Roof tilt in degrees (0 = flat, 90 = vertical).
    double roofTilt = SolarOrientation::DefaultTilt;
    // Compass direction the roof faces.
    Orientation orientation = SolarOrientation::DefaultOrientation;

    // Returns the peak power that applies to this house.
    double effectivePeakPower(const SimulationConfig &config) const;

    // Returns the yield factor of the roof in percent (100 = south, 30°).
    double yieldFactorPercent() const;

    // Returns the provider price that applies to this house.
    double effectiveProviderPrice(const SimulationConfig &config) const;

    // Returns the feed-in tariff that applies to this house.
    double effectiveFeedInTariff(const SimulationConfig &config) const;

    // Compares all attributes for equality.
    bool operator==(const House &other) const;

    // Compares all attributes for inequality.
    bool operator!=(const House &other) const;
};

using HouseList = std::vector<House>;

// Parses the default household list (format of data/houses.json, with the
// optional keys "provider_price", "feed_in_tariff", "peak_power",
// "roof_tilt" and "orientation"). The resulting houses are
// not part of the grid. Returns an empty list on error.
HouseList housesFromJson(const QByteArray &json);

// Overwrites the fields of a house with the values present in a JSON object
// (keys of houses.json plus "part_of_grid"). Missing values, values of the
// wrong type and values out of range keep the current value; null resets an
// optional value to the global default. The id is not changed.
void updateHouseFromJson(House &house, const QJsonObject &object);

// Converts a house to a JSON object with the keys of houses.json plus
// "part_of_grid"; empty optional values are written as null.
QJsonObject houseToJson(const House &house);

// Reads the default household list that is embedded as a resource.
HouseList defaultHouses();

// Returns the index of the house with the given id or -1.
int indexOfHouse(const HouseList &houses, const QString &id);

} // namespace NEnergy
