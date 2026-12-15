// SPDX-FileCopyrightText: 2026 Peter Altenbernd <peter.altenbernd@h-da.de>
// SPDX-License-Identifier: GPL-3.0-or-later

#pragma once

#include <QJsonObject>
#include <QString>

#include <optional>
#include <vector>

namespace NEnergy {

// Identifies one of the seventeen calculation parameters of the simulation.
enum class ConfigKey {
    InstalledPowerKwp,
    PerformanceRatio,
    TemperatureCoefficient,
    ReferenceTemperature,
    ConsumptionPerPersonPerDay,
    EvConsumptionPerDay,
    EvColdThreshold,
    EvColdIncreasePerDegree,
    HeatPumpThreshold,
    HeatPumpBasePerDegree,
    BaseGridPrice,
    MinGridPrice,
    MaxGridPrice,
    PriceSensitivity,
    Fee,
    AverageProviderPrice,
    FeedInTariff
};

// The groups the parameters are shown in on the settings page.
enum class ConfigGroup {
    EnergyGeneration,
    EnergyConsumption,
    GridPrice
};

// Describes how a parameter is stored, labelled and edited. Label, unit and
// tooltip are untranslated source strings (context "ConfigField").
struct ConfigField {
    ConfigKey key;
    QString jsonKey;
    QString label;
    QString unit;
    QString tooltip;
    ConfigGroup group;
    bool isPercent;
    bool isPrice;
    double step;
    double minimum;
    double maximum;
};

// All calculation parameters of the neighbourhood simulation. The default
// values are the CONFIG_DEFAULTS of the original Python backend, plus the
// EEG feed-in tariff that the original did not know.
struct SimulationConfig {
    double installedPowerKwp = 10.0;
    double performanceRatio = 0.8;
    double averageProviderPrice = 0.40;
    double baseGridPrice = 0.105;
    double minGridPrice = 0.04;
    double maxGridPrice = 0.40;
    double priceSensitivity = 0.5;
    double fee = 0.105;
    double consumptionPerPersonPerDay = 4.1;
    double evConsumptionPerDay = 6.25;
    double evColdThreshold = 10.0;
    double evColdIncreasePerDegree = 0.03;
    double heatPumpThreshold = 12.0;
    double heatPumpBasePerDegree = 1.0;
    double temperatureCoefficient = 0.004;
    double referenceTemperature = 15.0;
    // EEG feed-in tariff for surplus solar energy that is not sold in the
    // neighbourhood (partial feed-in, systems up to 10 kWp, commissioned
    // 1 Aug 2026 - 31 Jan 2027: 7.70 ct/kWh). 0 reproduces the original backend.
    double feedInTariff = 0.077;

    // Returns a configuration holding the default values.
    static SimulationConfig defaults();

    // Returns the metadata of all parameters in display order.
    static const std::vector<ConfigField> &fields();

    // Returns the metadata of a single parameter.
    static const ConfigField &field(ConfigKey key);

    // Returns the current value of a parameter.
    double value(ConfigKey key) const;

    // Changes the value of a parameter.
    void setValue(ConfigKey key, double newValue);

    // Looks up a parameter by its backend JSON key (e.g. "installed_power_kwp").
    static std::optional<ConfigKey> keyFromJson(const QString &jsonKey);

    // Serialises the configuration with the backend's JSON keys.
    QJsonObject toJson() const;

    // Builds a configuration from JSON; missing or invalid keys keep their defaults.
    static SimulationConfig fromJson(const QJsonObject &object);

    // Compares all parameters for equality.
    bool operator==(const SimulationConfig &other) const;

    // Compares all parameters for inequality.
    bool operator!=(const SimulationConfig &other) const;
};

} // namespace NEnergy
