// SPDX-FileCopyrightText: 2026 Peter Altenbernd <peter.altenbernd@h-da.de>
// SPDX-License-Identifier: GPL-3.0-or-later

#include "SimulationConfig.h"

#include <QCoreApplication>
#include <QJsonValue>

namespace NEnergy {

namespace {

// Creates the metadata table; strings are marked for translation in the
// "ConfigField" context and translated when they are displayed.
std::vector<ConfigField> buildFields()
{
    std::vector<ConfigField> fields;
    fields.reserve(17);

    // --- Energy generation -------------------------------------------------
    fields.push_back({ConfigKey::InstalledPowerKwp, QStringLiteral("installed_power_kwp"),
                      QStringLiteral(QT_TRANSLATE_NOOP("ConfigField", "Default Peak Power")),
                      QStringLiteral("kWp"),
                      QStringLiteral(QT_TRANSLATE_NOOP("ConfigField",
                          "Maximum solar panel capacity under ideal conditions. It applies to every house without an individual peak power (House Settings). Higher values increase the possible daily solar generation.")),
                      ConfigGroup::EnergyGeneration, false, false, 1.0, 0.0, 1000.0});
    fields.push_back({ConfigKey::PerformanceRatio, QStringLiteral("performance_ratio"),
                      QStringLiteral(QT_TRANSLATE_NOOP("ConfigField", "Performance Ratio")),
                      QStringLiteral("%"),
                      QStringLiteral(QT_TRANSLATE_NOOP("ConfigField",
                          "Efficiency factor for solar generation. It reduces the theoretical output to account for real-world losses such as inverter losses, shading, and panel inefficiency.")),
                      ConfigGroup::EnergyGeneration, true, false, 0.1, 0.0, 1.0});
    fields.push_back({ConfigKey::TemperatureCoefficient, QStringLiteral("temperature_coefficient"),
                      QStringLiteral(QT_TRANSLATE_NOOP("ConfigField", "Temperature Coefficient")),
                      QStringLiteral("%"),
                      QStringLiteral(QT_TRANSLATE_NOOP("ConfigField",
                          "Defines how much solar output changes when the temperature differs from the reference temperature. Higher temperatures usually reduce panel efficiency.")),
                      ConfigGroup::EnergyGeneration, true, false, 0.1, 0.0, 1.0});
    fields.push_back({ConfigKey::ReferenceTemperature, QStringLiteral("reference_temperature"),
                      QStringLiteral(QT_TRANSLATE_NOOP("ConfigField", "Reference Temperature")),
                      QStringLiteral("°C"),
                      QStringLiteral(QT_TRANSLATE_NOOP("ConfigField",
                          "Temperature used as the baseline for solar panel efficiency. Deviations from this value are used together with the temperature coefficient.")),
                      ConfigGroup::EnergyGeneration, false, false, 1.0, -50.0, 60.0});

    // --- Energy consumption ------------------------------------------------
    fields.push_back({ConfigKey::ConsumptionPerPersonPerDay, QStringLiteral("consumption_per_person_per_day"),
                      QStringLiteral(QT_TRANSLATE_NOOP("ConfigField", "Consumption / Person / Day")),
                      QStringLiteral("kWh"),
                      QStringLiteral(QT_TRANSLATE_NOOP("ConfigField",
                          "Base electricity consumption per person per day. This value is multiplied by the number of people in a household.")),
                      ConfigGroup::EnergyConsumption, false, false, 0.1, 0.0, 100.0});
    fields.push_back({ConfigKey::EvConsumptionPerDay, QStringLiteral("ev_consumption_per_day"),
                      QStringLiteral(QT_TRANSLATE_NOOP("ConfigField", "EV Consumption / Day")),
                      QStringLiteral("kWh"),
                      QStringLiteral(QT_TRANSLATE_NOOP("ConfigField",
                          "Daily electricity consumption added when a household owns an electric vehicle.")),
                      ConfigGroup::EnergyConsumption, false, false, 0.01, 0.0, 200.0});
    fields.push_back({ConfigKey::EvColdThreshold, QStringLiteral("ev_cold_threshold"),
                      QStringLiteral(QT_TRANSLATE_NOOP("ConfigField", "EV Cold Threshold")),
                      QStringLiteral("°C"),
                      QStringLiteral(QT_TRANSLATE_NOOP("ConfigField",
                          "Temperature below which EV consumption increases because cold weather reduces battery and charging efficiency.")),
                      ConfigGroup::EnergyConsumption, false, false, 1.0, -50.0, 60.0});
    fields.push_back({ConfigKey::EvColdIncreasePerDegree, QStringLiteral("ev_cold_increase_per_degree"),
                      QStringLiteral(QT_TRANSLATE_NOOP("ConfigField", "EV Cold Increase / Degree")),
                      QStringLiteral("%"),
                      QStringLiteral(QT_TRANSLATE_NOOP("ConfigField",
                          "Percentage increase in EV consumption for every degree below the EV cold threshold.")),
                      ConfigGroup::EnergyConsumption, true, false, 0.1, 0.0, 1.0});
    fields.push_back({ConfigKey::HeatPumpThreshold, QStringLiteral("heat_pump_threshold"),
                      QStringLiteral(QT_TRANSLATE_NOOP("ConfigField", "Heat Pump Threshold")),
                      QStringLiteral("°C"),
                      QStringLiteral(QT_TRANSLATE_NOOP("ConfigField",
                          "Temperature below which the heat pump starts consuming additional electricity for heating.")),
                      ConfigGroup::EnergyConsumption, false, false, 1.0, -50.0, 60.0});
    fields.push_back({ConfigKey::HeatPumpBasePerDegree, QStringLiteral("heat_pump_base_per_degree"),
                      QStringLiteral(QT_TRANSLATE_NOOP("ConfigField", "Heat Pump Base / Degree")),
                      QStringLiteral("kWh"),
                      QStringLiteral(QT_TRANSLATE_NOOP("ConfigField",
                          "Additional heat pump consumption per degree below the heat pump threshold.")),
                      ConfigGroup::EnergyConsumption, false, false, 1.0, 0.0, 100.0});

    // --- Grid price ----------------------------------------------------------
    fields.push_back({ConfigKey::BaseGridPrice, QStringLiteral("base_grid_price"),
                      QStringLiteral(QT_TRANSLATE_NOOP("ConfigField", "Base Grid Price")),
                      QStringLiteral("€/kWh"),
                      QStringLiteral(QT_TRANSLATE_NOOP("ConfigField",
                          "Starting price for local grid electricity before supply and demand adjustments are applied.")),
                      ConfigGroup::GridPrice, false, true, 0.01, 0.0, 10.0});
    fields.push_back({ConfigKey::MinGridPrice, QStringLiteral("min_grid_price"),
                      QStringLiteral(QT_TRANSLATE_NOOP("ConfigField", "Min Grid Price")),
                      QStringLiteral("€/kWh"),
                      QStringLiteral(QT_TRANSLATE_NOOP("ConfigField",
                          "Lowest possible local grid price after price adjustments. Prevents the calculated price from becoming unrealistically low.")),
                      ConfigGroup::GridPrice, false, true, 0.01, 0.0, 10.0});
    fields.push_back({ConfigKey::MaxGridPrice, QStringLiteral("max_grid_price"),
                      QStringLiteral(QT_TRANSLATE_NOOP("ConfigField", "Max Grid Price")),
                      QStringLiteral("€/kWh"),
                      QStringLiteral(QT_TRANSLATE_NOOP("ConfigField",
                          "Highest possible local grid price after price adjustments. Prevents the calculated price from becoming unrealistically high.")),
                      ConfigGroup::GridPrice, false, true, 0.01, 0.0, 10.0});
    fields.push_back({ConfigKey::PriceSensitivity, QStringLiteral("price_sensitivity"),
                      QStringLiteral(QT_TRANSLATE_NOOP("ConfigField", "Price Sensitivity")),
                      QString(),
                      QStringLiteral(QT_TRANSLATE_NOOP("ConfigField",
                          "Controls how strongly the local grid price reacts to surplus or shortage in the neighborhood grid.")),
                      ConfigGroup::GridPrice, false, false, 0.1, 0.0, 10.0});
    fields.push_back({ConfigKey::Fee, QStringLiteral("fee"),
                      QStringLiteral(QT_TRANSLATE_NOOP("ConfigField", "Grid Fee")),
                      QStringLiteral("€/kWh"),
                      QStringLiteral(QT_TRANSLATE_NOOP("ConfigField",
                          "Additional fee added to the local grid price for buyers. This represents grid usage or transaction costs.")),
                      ConfigGroup::GridPrice, false, true, 0.01, 0.0, 10.0});
    fields.push_back({ConfigKey::AverageProviderPrice, QStringLiteral("average_provider_price"),
                      QStringLiteral(QT_TRANSLATE_NOOP("ConfigField", "Default Provider Price")),
                      QStringLiteral("€/kWh"),
                      QStringLiteral(QT_TRANSLATE_NOOP("ConfigField",
                          "Electricity price of a regular provider. It applies to every house without an individual provider price (House Settings) and is used to compare local grid prices and calculate savings.")),
                      ConfigGroup::GridPrice, false, true, 0.01, 0.0, 10.0});
    fields.push_back({ConfigKey::FeedInTariff, QStringLiteral("feed_in_tariff"),
                      QStringLiteral(QT_TRANSLATE_NOOP("ConfigField", "Feed-in Tariff (EEG)")),
                      QStringLiteral("€/kWh"),
                      QStringLiteral(QT_TRANSLATE_NOOP("ConfigField",
                          "Statutory feed-in tariff (EEG) for surplus solar energy that is not sold in the neighbourhood and is fed into the public grid. It applies to every house without an individual feed-in tariff (House Settings). Default: 7.70 ct/kWh for partial feed-in of systems up to 10 kWp commissioned from 1 August 2026. 0 means the surplus is not paid, as in the original application.")),
                      ConfigGroup::GridPrice, false, true, 0.001, 0.0, 10.0});
    return fields;
}

} // namespace

// Returns a configuration with the backend's default values.
SimulationConfig SimulationConfig::defaults()
{
    return SimulationConfig{};
}

// Returns the lazily created, immutable parameter metadata table.
const std::vector<ConfigField> &SimulationConfig::fields()
{
    static const std::vector<ConfigField> table = buildFields();
    return table;
}

// Finds the metadata entry for a key (the table covers every key).
const ConfigField &SimulationConfig::field(ConfigKey key)
{
    const std::vector<ConfigField> &table = fields();
    for (const ConfigField &entry : table) {
        if (entry.key == key) {
            return entry;
        }
    }
    return table.front();
}

// Maps a parameter key to the corresponding member value.
double SimulationConfig::value(ConfigKey key) const
{
    switch (key) {
    case ConfigKey::InstalledPowerKwp: return installedPowerKwp;
    case ConfigKey::PerformanceRatio: return performanceRatio;
    case ConfigKey::TemperatureCoefficient: return temperatureCoefficient;
    case ConfigKey::ReferenceTemperature: return referenceTemperature;
    case ConfigKey::ConsumptionPerPersonPerDay: return consumptionPerPersonPerDay;
    case ConfigKey::EvConsumptionPerDay: return evConsumptionPerDay;
    case ConfigKey::EvColdThreshold: return evColdThreshold;
    case ConfigKey::EvColdIncreasePerDegree: return evColdIncreasePerDegree;
    case ConfigKey::HeatPumpThreshold: return heatPumpThreshold;
    case ConfigKey::HeatPumpBasePerDegree: return heatPumpBasePerDegree;
    case ConfigKey::BaseGridPrice: return baseGridPrice;
    case ConfigKey::MinGridPrice: return minGridPrice;
    case ConfigKey::MaxGridPrice: return maxGridPrice;
    case ConfigKey::PriceSensitivity: return priceSensitivity;
    case ConfigKey::Fee: return fee;
    case ConfigKey::AverageProviderPrice: return averageProviderPrice;
    case ConfigKey::FeedInTariff: return feedInTariff;
    }
    return 0.0;
}

// Writes a value into the member that belongs to the key.
void SimulationConfig::setValue(ConfigKey key, double newValue)
{
    switch (key) {
    case ConfigKey::InstalledPowerKwp: installedPowerKwp = newValue; break;
    case ConfigKey::PerformanceRatio: performanceRatio = newValue; break;
    case ConfigKey::TemperatureCoefficient: temperatureCoefficient = newValue; break;
    case ConfigKey::ReferenceTemperature: referenceTemperature = newValue; break;
    case ConfigKey::ConsumptionPerPersonPerDay: consumptionPerPersonPerDay = newValue; break;
    case ConfigKey::EvConsumptionPerDay: evConsumptionPerDay = newValue; break;
    case ConfigKey::EvColdThreshold: evColdThreshold = newValue; break;
    case ConfigKey::EvColdIncreasePerDegree: evColdIncreasePerDegree = newValue; break;
    case ConfigKey::HeatPumpThreshold: heatPumpThreshold = newValue; break;
    case ConfigKey::HeatPumpBasePerDegree: heatPumpBasePerDegree = newValue; break;
    case ConfigKey::BaseGridPrice: baseGridPrice = newValue; break;
    case ConfigKey::MinGridPrice: minGridPrice = newValue; break;
    case ConfigKey::MaxGridPrice: maxGridPrice = newValue; break;
    case ConfigKey::PriceSensitivity: priceSensitivity = newValue; break;
    case ConfigKey::Fee: fee = newValue; break;
    case ConfigKey::AverageProviderPrice: averageProviderPrice = newValue; break;
    case ConfigKey::FeedInTariff: feedInTariff = newValue; break;
    }
}

// Translates a backend JSON key into a parameter key.
std::optional<ConfigKey> SimulationConfig::keyFromJson(const QString &jsonKey)
{
    for (const ConfigField &entry : fields()) {
        if (entry.jsonKey == jsonKey) {
            return entry.key;
        }
    }
    return std::nullopt;
}

// Writes every parameter under its backend JSON key.
QJsonObject SimulationConfig::toJson() const
{
    QJsonObject object;
    for (const ConfigField &entry : fields()) {
        object.insert(entry.jsonKey, value(entry.key));
    }
    return object;
}

// Reads all known numeric keys from JSON and ignores everything else.
SimulationConfig SimulationConfig::fromJson(const QJsonObject &object)
{
    SimulationConfig config;
    for (const ConfigField &entry : fields()) {
        const QJsonValue jsonValue = object.value(entry.jsonKey);
        if (jsonValue.isDouble()) {
            config.setValue(entry.key, jsonValue.toDouble());
        }
    }
    return config;
}

// Two configurations are equal when every parameter is equal.
bool SimulationConfig::operator==(const SimulationConfig &other) const
{
    for (const ConfigField &entry : fields()) {
        if (value(entry.key) != other.value(entry.key)) {
            return false;
        }
    }
    return true;
}

// Negation of operator==.
bool SimulationConfig::operator!=(const SimulationConfig &other) const
{
    return !(*this == other);
}

} // namespace NEnergy
