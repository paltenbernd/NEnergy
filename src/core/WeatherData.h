// SPDX-FileCopyrightText: 2026 Peter Altenbernd <peter.altenbernd@h-da.de>
// SPDX-License-Identifier: GPL-3.0-or-later

#pragma once

#include <QByteArray>
#include <QString>

#include <array>

namespace NEnergy {

// Averaged weather of one day of the year.
struct DayWeather {
    int day = 0;
    double solarIrradiation = 0.0; // W/m², "G(i)" in the data set
    double avgTemp = 0.0;          // °C
    bool valid = false;
};

// The yearly weather data set (avg_daily_data.json) indexed by day of year.
class WeatherData
{
public:
    static constexpr int FirstDay = 1;
    static constexpr int LastDay = 365;

    // Creates an empty data set.
    WeatherData() = default;

    // Parses the JSON data set; the "MM-DD" keys are mapped to the day of
    // year of 2021 exactly as the Python backend does. Returns false on error.
    bool loadFromJson(const QByteArray &json);

    // Loads the embedded data set from the resources.
    bool loadFromResource();

    // Returns true if weather data exists for the given day of year.
    bool hasDay(int day) const;

    // Returns the weather of a day (an invalid entry if there is none).
    DayWeather day(int day) const;

    // Returns the number of days with valid data.
    int dayCount() const;

    // Returns a description of the last loading error.
    QString errorString() const;

private:
    std::array<DayWeather, LastDay + 1> m_days{};
    QString m_error;
};

} // namespace NEnergy
