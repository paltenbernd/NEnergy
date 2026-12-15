// SPDX-FileCopyrightText: 2026 Peter Altenbernd <peter.altenbernd@h-da.de>
// SPDX-License-Identifier: GPL-3.0-or-later

#pragma once

#include "House.h"
#include "SimulationConfig.h"
#include "WeatherData.h"

#include <QHash>
#include <QString>

#include <memory>
#include <vector>

namespace NEnergy {

// Neighbourhood values of one simulated day (an entry of /panel-details).
struct DayPanel {
    int day = 0;
    bool valid = false;
    double avgTemp = 0.0;
    double solarIrradiation = 0.0;
    double totalGeneration = 0.0;
    double totalConsumption = 0.0;
    double netFlow = 0.0;
    double accumulatedTotalGeneration = 0.0;
    double accumulatedTotalConsumption = 0.0;
    double accumulatedNetFlow = 0.0;
    double currentGridPriceSeller = -1.0;
    double currentGridPriceBuyer = -1.0;
    double currentVsAveragePriceDifferenceSeller = 0.0;
    double currentVsAveragePriceDifferenceBuyer = 0.0;
};

// Values of one house on one day (an entry of /houses-details).
struct HouseDayDetail {
    double currentPowerGeneration = 0.0;
    double currentPowerConsumption = 0.0;
    double currentSavings = 0.0;
    double currentGains = 0.0;
    double totalPowerGeneration = 0.0;
    double totalPowerConsumption = 0.0;
    double totalSavings = 0.0;
    double totalGains = 0.0;
};

// Yearly averages (the "averages" entry of /panel-details).
struct YearlyAverages {
    double averagePriceSeller = -1.0;
    double averagePriceBuyer = -1.0;
    double averageVsProviderPriceDifferenceSeller = 0.0;
    double averageVsProviderPriceDifferenceBuyer = 0.0;
    double averageGainsSolarPerYear = 0.0;
    double averageSavingsNonSolarPerYear = 0.0;
    // Provider price the buyers compare with: the global default, or the
    // mean of the individual provider prices of the buying houses.
    double averageProviderPrice = 0.0;
};

// The complete result of simulating one year for a set of houses and a
// configuration. It reproduces calculate_panel_details() and
// calculate_houses_details() of the Python backend, but evaluates every day
// only once. Instances are immutable and shared via std::shared_ptr.
class SimulationResult
{
public:
    // Simulates the whole year.
    static std::shared_ptr<const SimulationResult> compute(const HouseList &houses, const WeatherData &weather,
                                                           const SimulationConfig &config);

    // Returns the panel values of a day (invalid entry for unknown days).
    DayPanel panel(int day) const;

    // Returns the values of a house on a day (zeros if unknown).
    HouseDayDetail houseDetail(int day, const QString &houseId) const;

    // Returns the yearly averages.
    YearlyAverages averages() const;

    // Returns true if the grid has at least one seller and one buyer.
    bool validGrid() const;

    // Returns the houses the result was computed for.
    const HouseList &houses() const;

    // Returns the configuration the result was computed for.
    const SimulationConfig &config() const;

    // Creates an empty result (no valid days); normally use compute().
    SimulationResult() = default;

private:
    HouseList m_houses;
    SimulationConfig m_config;
    bool m_validGrid = false;
    YearlyAverages m_averages;
    std::vector<DayPanel> m_panels;                       // index = day
    std::vector<std::vector<HouseDayDetail>> m_details;   // [day][house index]
    QHash<QString, int> m_houseIndex;
};

} // namespace NEnergy
