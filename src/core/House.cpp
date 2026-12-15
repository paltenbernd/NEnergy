// SPDX-FileCopyrightText: 2026 Peter Altenbernd <peter.altenbernd@h-da.de>
// SPDX-License-Identifier: GPL-3.0-or-later

#include "House.h"

#include <QFile>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>

namespace NEnergy {

// Own provider price or the global default.
double House::effectiveProviderPrice(const SimulationConfig &config) const
{
    return providerPrice.value_or(config.averageProviderPrice);
}

// Own feed-in tariff or the global one.
double House::effectiveFeedInTariff(const SimulationConfig &config) const
{
    return feedInTariff.value_or(config.feedInTariff);
}

// Own peak power or the global default.
double House::effectivePeakPower(const SimulationConfig &config) const
{
    return peakPower.value_or(config.installedPowerKwp);
}

// Yield factor of orientation and tilt from the yield table.
double House::yieldFactorPercent() const
{
    return SolarOrientation::yieldFactorPercent(orientation, roofTilt);
}

// Two houses are equal if all their attributes are equal.
bool House::operator==(const House &other) const
{
    return id == other.id && hasSolar == other.hasSolar && persons == other.persons
           && hasHeatPump == other.hasHeatPump && evCount == other.evCount
           && partOfGrid == other.partOfGrid && providerPrice == other.providerPrice
           && feedInTariff == other.feedInTariff && peakPower == other.peakPower && roofTilt == other.roofTilt
           && orientation == other.orientation;
}

// Negation of operator==.
bool House::operator!=(const House &other) const
{
    return !(*this == other);
}

// Converts the JSON array of the backend's houses.json into house records.
HouseList housesFromJson(const QByteArray &json)
{
    HouseList houses;
    const QJsonDocument document = QJsonDocument::fromJson(json);
    if (!document.isArray()) {
        return houses;
    }
    const QJsonArray array = document.array();
    houses.reserve(static_cast<std::size_t>(array.size()));
    for (const QJsonValue &entry : array) {
        const QJsonObject object = entry.toObject();
        House house;
        house.id = object.value(QStringLiteral("id")).toString();
        updateHouseFromJson(house, object);
        // The default list never starts with houses in the grid.
        house.partOfGrid = false;
        if (!house.id.isEmpty()) {
            houses.push_back(house);
        }
    }
    return houses;
}

namespace {

// Reads a 0/1 number or a boolean; other types leave the flag unchanged.
void readFlag(const QJsonValue &value, bool &flag)
{
    if (value.isBool()) {
        flag = value.toBool();
    } else if (value.isDouble()) {
        flag = value.toDouble() != 0.0;
    }
}

// Reads a non-negative whole number; other values leave the count unchanged.
void readCount(const QJsonValue &value, int &count)
{
    if (value.isDouble() && value.toDouble() >= 0.0 && value.toDouble() <= 1000.0) {
        count = static_cast<int>(value.toDouble());
    }
}

// Reads an optional non-negative number: null clears it, numbers set it.
void readOptional(const QJsonObject &object, const QString &key, std::optional<double> &target)
{
    if (!object.contains(key)) {
        return;
    }
    const QJsonValue value = object.value(key);
    if (value.isNull()) {
        target.reset();
    } else if (value.isDouble() && value.toDouble() >= 0.0) {
        target = value.toDouble();
    }
}

// Writes an optional value as number or null.
QJsonValue optionalToJson(const std::optional<double> &value)
{
    return value.has_value() ? QJsonValue(*value) : QJsonValue(QJsonValue::Null);
}

} // namespace

// Applies all known keys that carry a valid value.
void updateHouseFromJson(House &house, const QJsonObject &object)
{
    readFlag(object.value(QStringLiteral("solar_p")), house.hasSolar);
    readCount(object.value(QStringLiteral("people")), house.persons);
    readFlag(object.value(QStringLiteral("heat_pump")), house.hasHeatPump);
    readCount(object.value(QStringLiteral("ev")), house.evCount);
    readFlag(object.value(QStringLiteral("part_of_grid")), house.partOfGrid);
    // Optional per-house prices and peak power; null means the global default.
    readOptional(object, QStringLiteral("provider_price"), house.providerPrice);
    readOptional(object, QStringLiteral("feed_in_tariff"), house.feedInTariff);
    readOptional(object, QStringLiteral("peak_power"), house.peakPower);
    // Solar system of the house; invalid values keep the current ones.
    const QJsonValue tilt = object.value(QStringLiteral("roof_tilt"));
    if (tilt.isDouble() && tilt.toDouble() >= SolarOrientation::MinimumTilt
        && tilt.toDouble() <= SolarOrientation::MaximumTilt) {
        house.roofTilt = tilt.toDouble();
    }
    const std::optional<Orientation> orientation =
        SolarOrientation::fromCode(object.value(QStringLiteral("orientation")).toString());
    if (orientation.has_value()) {
        house.orientation = *orientation;
    }
}

// Same keys as houses.json; flags as 0/1 like the original data.
QJsonObject houseToJson(const House &house)
{
    QJsonObject object;
    object.insert(QStringLiteral("id"), house.id);
    object.insert(QStringLiteral("solar_p"), house.hasSolar ? 1 : 0);
    object.insert(QStringLiteral("people"), house.persons);
    object.insert(QStringLiteral("heat_pump"), house.hasHeatPump ? 1 : 0);
    object.insert(QStringLiteral("ev"), house.evCount);
    object.insert(QStringLiteral("part_of_grid"), house.partOfGrid);
    object.insert(QStringLiteral("provider_price"), optionalToJson(house.providerPrice));
    object.insert(QStringLiteral("feed_in_tariff"), optionalToJson(house.feedInTariff));
    object.insert(QStringLiteral("peak_power"), optionalToJson(house.peakPower));
    object.insert(QStringLiteral("roof_tilt"), house.roofTilt);
    object.insert(QStringLiteral("orientation"), SolarOrientation::code(house.orientation));
    return object;
}

// Loads the embedded default houses resource.
HouseList defaultHouses()
{
    QFile file(QStringLiteral(":/data/houses.json"));
    if (!file.open(QIODevice::ReadOnly)) {
        return {};
    }
    return housesFromJson(file.readAll());
}

// Linear search for a house id.
int indexOfHouse(const HouseList &houses, const QString &id)
{
    for (std::size_t index = 0; index < houses.size(); ++index) {
        if (houses[index].id == id) {
            return static_cast<int>(index);
        }
    }
    return -1;
}

} // namespace NEnergy
