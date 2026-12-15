// SPDX-FileCopyrightText: 2026 Peter Altenbernd <peter.altenbernd@h-da.de>
// SPDX-License-Identifier: GPL-3.0-or-later

#include "WeatherData.h"

#include <QDate>
#include <QFile>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QStringList>

namespace NEnergy {

// Parses the data set and fills the per-day table.
bool WeatherData::loadFromJson(const QByteArray &json)
{
    m_days = {};
    m_error.clear();
    QJsonParseError parseError{};
    const QJsonDocument document = QJsonDocument::fromJson(json, &parseError);
    if (parseError.error != QJsonParseError::NoError || !document.isArray()) {
        m_error = parseError.errorString();
        return false;
    }
    for (const QJsonValue &entry : document.array()) {
        const QJsonObject object = entry.toObject();
        const QStringList parts = object.value(QStringLiteral("day")).toString().split(QLatin1Char('-'));
        if (parts.size() != 2) {
            continue;
        }
        const QDate date(2021, parts.at(0).toInt(), parts.at(1).toInt());
        if (!date.isValid()) {
            continue;
        }
        DayWeather weather;
        weather.day = date.dayOfYear();
        weather.solarIrradiation = object.value(QStringLiteral("G(i)")).toDouble();
        weather.avgTemp = object.value(QStringLiteral("avg_temp")).toDouble();
        weather.valid = true;
        if (weather.day >= FirstDay && weather.day <= LastDay) {
            m_days[static_cast<std::size_t>(weather.day)] = weather;
        }
    }
    if (dayCount() == 0) {
        m_error = QStringLiteral("no weather entries found");
        return false;
    }
    return true;
}

// Loads ":/data/avg_daily_data.json".
bool WeatherData::loadFromResource()
{
    QFile file(QStringLiteral(":/data/avg_daily_data.json"));
    if (!file.open(QIODevice::ReadOnly)) {
        m_error = file.errorString();
        return false;
    }
    return loadFromJson(file.readAll());
}

// Checks whether the day is in range and has data.
bool WeatherData::hasDay(int day) const
{
    return day >= FirstDay && day <= LastDay && m_days[static_cast<std::size_t>(day)].valid;
}

// Returns the stored entry or an invalid one.
DayWeather WeatherData::day(int day) const
{
    if (day < FirstDay || day > LastDay) {
        return DayWeather{};
    }
    return m_days[static_cast<std::size_t>(day)];
}

// Counts the valid entries.
int WeatherData::dayCount() const
{
    int count = 0;
    for (const DayWeather &weather : m_days) {
        if (weather.valid) {
            ++count;
        }
    }
    return count;
}

// Returns the last error message.
QString WeatherData::errorString() const
{
    return m_error;
}

} // namespace NEnergy
