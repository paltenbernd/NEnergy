// SPDX-FileCopyrightText: 2026 Peter Altenbernd <peter.altenbernd@h-da.de>
// SPDX-License-Identifier: GPL-3.0-or-later

#include "SettingsDocument.h"

#include "AppInfo.h"

#include <QCoreApplication>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonParseError>

namespace NEnergy {

namespace {

const QString ApplicationKey = QStringLiteral("application");
const QString TypeKey = QStringLiteral("type");
const QString TypeValue = QStringLiteral("settings");
const QString FormatKey = QStringLiteral("formatVersion");
const QString VersionKey = QStringLiteral("version");
const QString CalculationKey = QStringLiteral("calculation");
const QString HousesKey = QStringLiteral("houses");
const QString NotificationsKey = QStringLiteral("notifications");
const QString SimulationKey = QStringLiteral("simulation");
const QString YearKey = QStringLiteral("year");

// Lowest and highest year the timeline accepts.
constexpr int MinimumYear = 1900;
constexpr int MaximumYear = 2200;

// Stores an error text if the caller wants one.
void setError(QString *errorMessage, const QString &text)
{
    if (errorMessage) {
        *errorMessage = text;
    }
}

// Reads a boolean value; other types keep the current value.
void readBool(const QJsonObject &object, const QString &key, bool &target)
{
    const QJsonValue value = object.value(key);
    if (value.isBool()) {
        target = value.toBool();
    }
}

// Notification preferences as JSON object.
QJsonObject notificationsToJson(const NotificationSettings &settings)
{
    QJsonObject object;
    object.insert(QStringLiteral("enabled"), settings.enabled);
    object.insert(QStringLiteral("simulationFinished"), settings.simulationFinished);
    object.insert(QStringLiteral("priceThreshold"), settings.priceThreshold);
    object.insert(QStringLiteral("priceThresholdValue"), settings.priceThresholdValue);
    object.insert(QStringLiteral("netFlowFlip"), settings.netFlowFlip);
    object.insert(QStringLiteral("settingsChanged"), settings.settingsChanged);
    return object;
}

// Reads the notification preferences; invalid values keep the defaults.
NotificationSettings notificationsFromJson(const QJsonObject &object)
{
    NotificationSettings settings;
    readBool(object, QStringLiteral("enabled"), settings.enabled);
    readBool(object, QStringLiteral("simulationFinished"), settings.simulationFinished);
    readBool(object, QStringLiteral("priceThreshold"), settings.priceThreshold);
    const QJsonValue threshold = object.value(QStringLiteral("priceThresholdValue"));
    if (threshold.isDouble() && threshold.toDouble() >= 0.0) {
        settings.priceThresholdValue = threshold.toDouble();
    }
    readBool(object, QStringLiteral("netFlowFlip"), settings.netFlowFlip);
    readBool(object, QStringLiteral("settingsChanged"), settings.settingsChanged);
    return settings;
}

} // namespace

// Defaults of every part of the document.
SettingsDocument SettingsDocument::defaults(const HouseList &defaultHouses, int year)
{
    SettingsDocument document;
    document.config = SimulationConfig::defaults();
    document.houses = defaultHouses;
    for (House &house : document.houses) {
        house.partOfGrid = false;
    }
    document.year = year;
    return document;
}

// Checks the file type, then applies the values on top of the defaults.
std::optional<SettingsDocument> SettingsDocument::fromJson(const QByteArray &text, const HouseList &defaultHouses,
                                                           int defaultYear, QString *errorMessage)
{
    QJsonParseError parseError;
    const QJsonDocument json = QJsonDocument::fromJson(text, &parseError);
    if (parseError.error != QJsonParseError::NoError) {
        setError(errorMessage, QCoreApplication::translate("SettingsDocument", "The file is not valid JSON (%1).")
                                   .arg(parseError.errorString()));
        return std::nullopt;
    }
    const QJsonObject root = json.object();
    if (!json.isObject() || root.value(ApplicationKey).toString() != AppInfo::name()
        || root.value(TypeKey).toString() != TypeValue) {
        setError(errorMessage,
                 QCoreApplication::translate("SettingsDocument", "The file is not a settings file of NEnergy."));
        return std::nullopt;
    }
    if (root.value(FormatKey).toInt(0) > FormatVersion) {
        setError(errorMessage, QCoreApplication::translate("SettingsDocument",
                                                           "The file was written by a newer version of NEnergy."));
        return std::nullopt;
    }

    SettingsDocument document = defaults(defaultHouses, defaultYear);
    const QJsonObject calculation = root.value(CalculationKey).toObject();
    for (const ConfigField &field : SimulationConfig::fields()) {
        const QJsonValue value = calculation.value(field.jsonKey);
        if (value.isDouble() && value.toDouble() >= field.minimum && value.toDouble() <= field.maximum) {
            document.config.setValue(field.key, value.toDouble());
        }
    }
    const QJsonArray houses = root.value(HousesKey).toArray();
    for (const QJsonValue &entry : houses) {
        const QJsonObject object = entry.toObject();
        const int index = indexOfHouse(document.houses, object.value(QStringLiteral("id")).toString());
        if (index >= 0) {
            updateHouseFromJson(document.houses[static_cast<std::size_t>(index)], object);
        }
    }
    document.notifications = notificationsFromJson(root.value(NotificationsKey).toObject());
    const QJsonValue year = root.value(SimulationKey).toObject().value(YearKey);
    if (year.isDouble() && year.toDouble() >= MinimumYear && year.toDouble() <= MaximumYear) {
        document.year = static_cast<int>(year.toDouble());
    }
    return document;
}

// Meta data first, then the four parts.
QJsonObject SettingsDocument::toJson() const
{
    QJsonObject root;
    root.insert(ApplicationKey, AppInfo::name());
    root.insert(TypeKey, TypeValue);
    root.insert(FormatKey, FormatVersion);
    root.insert(VersionKey, AppInfo::version());
    QJsonObject calculation;
    for (const ConfigField &field : SimulationConfig::fields()) {
        calculation.insert(field.jsonKey, config.value(field.key));
    }
    root.insert(CalculationKey, calculation);
    QJsonArray houseArray;
    for (const House &house : houses) {
        houseArray.append(houseToJson(house));
    }
    root.insert(HousesKey, houseArray);
    root.insert(NotificationsKey, notificationsToJson(notifications));
    QJsonObject simulation;
    simulation.insert(YearKey, year);
    root.insert(SimulationKey, simulation);
    return root;
}

// Indented text for readable files.
QByteArray SettingsDocument::toJsonText() const
{
    return QJsonDocument(toJson()).toJson(QJsonDocument::Indented);
}

// Compares all settings.
bool SettingsDocument::operator==(const SettingsDocument &other) const
{
    return config == other.config && houses == other.houses && notifications == other.notifications
           && year == other.year;
}

// Negation of operator==.
bool SettingsDocument::operator!=(const SettingsDocument &other) const
{
    return !(*this == other);
}

} // namespace NEnergy
