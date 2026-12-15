// SPDX-FileCopyrightText: 2026 Peter Altenbernd <peter.altenbernd@h-da.de>
// SPDX-License-Identifier: GPL-3.0-or-later

#include "SimulationResult.h"

#include "EnergyCalculator.h"
#include "PyRound.h"

namespace NEnergy {

// Evaluates every day once and derives panel values, house details and
// yearly averages exactly like the Python endpoints do.
std::shared_ptr<const SimulationResult> SimulationResult::compute(const HouseList &houses, const WeatherData &weather,
                                                                  const SimulationConfig &config)
{
    std::shared_ptr<SimulationResult> result = std::make_shared<SimulationResult>();
    result->m_houses = houses;
    result->m_config = config;
    result->m_validGrid = EnergyCalculator::hasValidEnergyGrid(houses);
    result->m_panels.assign(WeatherData::LastDay + 1, DayPanel{});
    result->m_details.assign(WeatherData::LastDay + 1, std::vector<HouseDayDetail>{});
    for (std::size_t index = 0; index < houses.size(); ++index) {
        result->m_houseIndex.insert(houses[index].id, static_cast<int>(index));
    }

    // Day values (calculate_day_grid_values) - computed once per day.
    std::vector<DayGridValues> dayValues(WeatherData::LastDay + 1);
    std::vector<int> days;
    for (int day = WeatherData::FirstDay; day <= WeatherData::LastDay; ++day) {
        if (!weather.hasDay(day)) {
            continue;
        }
        const DayWeather dayWeather = weather.day(day);
        dayValues[static_cast<std::size_t>(day)] =
            EnergyCalculator::dayGridValues(houses, dayWeather.solarIrradiation, dayWeather.avgTemp, config);
        days.push_back(day);
    }

    // Average grid prices (calculate_average_grid_prices).
    double averageSeller = -1.0;
    double averageBuyer = -1.0;
    if (result->m_validGrid) {
        double totalSeller = 0.0;
        double totalBuyer = 0.0;
        for (const int day : days) {
            totalSeller += dayValues[static_cast<std::size_t>(day)].sellerPrice;
            totalBuyer += dayValues[static_cast<std::size_t>(day)].buyerPrice;
        }
        if (days.empty()) {
            averageSeller = 0.0;
            averageBuyer = 0.0;
        } else {
            averageSeller = pyRound(totalSeller / static_cast<double>(days.size()), 2);
            averageBuyer = pyRound(totalBuyer / static_cast<double>(days.size()), 2);
        }
    }

    // Yearly average savings and gains (calculate_yearly_average_savings_gains)
    // and per-house details (calculate_houses_details).
    int solarHouseCount = 0;
    int nonSolarHouseCount = 0;
    for (const House &house : houses) {
        if (!house.partOfGrid) {
            continue;
        }
        if (house.hasSolar) {
            ++solarHouseCount;
        } else {
            ++nonSolarHouseCount;
        }
    }
    double totalGainsSolar = 0.0;
    double totalSavingsNonSolar = 0.0;
    std::vector<double> runningGeneration(houses.size(), 0.0);
    std::vector<double> runningConsumption(houses.size(), 0.0);
    std::vector<double> runningSavings(houses.size(), 0.0);
    std::vector<double> runningGains(houses.size(), 0.0);

    double accumulatedGeneration = 0.0;
    double accumulatedConsumption = 0.0;
    double accumulatedNetFlow = 0.0;

    for (const int day : days) {
        const DayGridValues &values = dayValues[static_cast<std::size_t>(day)];
        const std::vector<HouseSavings> savings =
            EnergyCalculator::houseSavingsGains(values.houses, values.sellerPrice, values.buyerPrice, config);

        for (const HouseSavings &entry : savings) {
            if (entry.hasSolar) {
                totalGainsSolar += entry.gains;
            } else {
                totalSavingsNonSolar += entry.savings;
            }
        }

        std::vector<HouseDayDetail> &dayDetails = result->m_details[static_cast<std::size_t>(day)];
        dayDetails.resize(houses.size());
        for (std::size_t index = 0; index < values.houses.size(); ++index) {
            const HouseDay &houseDay = values.houses[index];
            double currentSavings = 0.0;
            double currentGains = 0.0;
            for (const HouseSavings &entry : savings) {
                if (entry.id == houseDay.house.id) {
                    currentSavings = entry.savings;
                    currentGains = entry.gains;
                    break;
                }
            }
            runningSavings[index] += currentSavings;
            runningGains[index] += currentGains;
            runningGeneration[index] += houseDay.generation;
            runningConsumption[index] += houseDay.consumption;

            HouseDayDetail detail;
            detail.currentPowerGeneration = houseDay.generation;
            detail.currentPowerConsumption = houseDay.consumption;
            detail.currentSavings = currentSavings;
            detail.currentGains = currentGains;
            detail.totalPowerGeneration = pyRound(runningGeneration[index], 1);
            detail.totalPowerConsumption = pyRound(runningConsumption[index], 1);
            detail.totalSavings = pyRound(runningSavings[index], 2);
            detail.totalGains = pyRound(runningGains[index], 2);
            dayDetails[index] = detail;
        }

        // Grid state and panel values (calculate_grid_state, calculate_panel_details).
        const DayWeather dayWeather = weather.day(day);
        DayPanel panel;
        panel.day = day;
        panel.valid = true;
        panel.avgTemp = dayWeather.avgTemp;
        panel.solarIrradiation = dayWeather.solarIrradiation;
        panel.totalGeneration = values.totals.totalGeneration;
        panel.totalConsumption = values.totals.totalConsumption;
        panel.netFlow = values.netFlow;
        accumulatedGeneration += panel.totalGeneration;
        accumulatedConsumption += panel.totalConsumption;
        accumulatedNetFlow += panel.netFlow;
        panel.accumulatedTotalGeneration = pyRound(accumulatedGeneration, 1);
        panel.accumulatedTotalConsumption = pyRound(accumulatedConsumption, 1);
        panel.accumulatedNetFlow = pyRound(accumulatedNetFlow, 1);
        panel.currentGridPriceSeller = result->m_validGrid ? values.sellerPrice : -1.0;
        panel.currentGridPriceBuyer = result->m_validGrid ? values.buyerPrice : -1.0;
        panel.currentVsAveragePriceDifferenceSeller =
            EnergyCalculator::currentVsAveragePriceDifference(panel.currentGridPriceSeller, averageSeller);
        panel.currentVsAveragePriceDifferenceBuyer =
            EnergyCalculator::currentVsAveragePriceDifference(panel.currentGridPriceBuyer, averageBuyer);
        result->m_panels[static_cast<std::size_t>(day)] = panel;
    }

    // Provider price for the comparison: mean of the buyers in the grid (all
    // houses if there are none). Without individual prices this is exactly
    // the global default, as in the original backend.
    std::vector<double> providerPrices;
    for (const House &house : houses) {
        if (house.partOfGrid && !house.hasSolar) {
            providerPrices.push_back(house.effectiveProviderPrice(config));
        }
    }
    if (providerPrices.empty()) {
        for (const House &house : houses) {
            providerPrices.push_back(house.effectiveProviderPrice(config));
        }
    }
    double providerPrice = config.averageProviderPrice;
    if (!providerPrices.empty()) {
        bool allEqual = true;
        for (const double price : providerPrices) {
            allEqual = allEqual && price == providerPrices.front();
        }
        providerPrice = allEqual ? providerPrices.front()
                                 : pyRound(pySum(providerPrices) / static_cast<double>(providerPrices.size()), 4);
    }

    YearlyAverages &averages = result->m_averages;
    averages.averagePriceSeller = days.empty() ? -1.0 : averageSeller;
    averages.averagePriceBuyer = days.empty() ? -1.0 : averageBuyer;
    averages.averageVsProviderPriceDifferenceSeller =
        averages.averagePriceSeller != -1.0
            ? EnergyCalculator::averageVsProviderPriceDifference(averages.averagePriceSeller, providerPrice)
            : 0.0;
    averages.averageVsProviderPriceDifferenceBuyer =
        averages.averagePriceBuyer != -1.0
            ? EnergyCalculator::averageVsProviderPriceDifference(averages.averagePriceBuyer, providerPrice)
            : 0.0;
    averages.averageGainsSolarPerYear =
        pyRound(solarHouseCount > 0 ? totalGainsSolar / solarHouseCount : 0.0, 2);
    averages.averageSavingsNonSolarPerYear =
        pyRound(nonSolarHouseCount > 0 ? totalSavingsNonSolar / nonSolarHouseCount : 0.0, 2);
    averages.averageProviderPrice = providerPrice;
    return result;
}

// Returns the stored panel of a day.
DayPanel SimulationResult::panel(int day) const
{
    if (day < WeatherData::FirstDay || day >= static_cast<int>(m_panels.size())) {
        return DayPanel{};
    }
    return m_panels[static_cast<std::size_t>(day)];
}

// Returns the stored detail of a house on a day.
HouseDayDetail SimulationResult::houseDetail(int day, const QString &houseId) const
{
    if (day < WeatherData::FirstDay || day >= static_cast<int>(m_details.size())) {
        return HouseDayDetail{};
    }
    const std::vector<HouseDayDetail> &dayDetails = m_details[static_cast<std::size_t>(day)];
    const int index = m_houseIndex.value(houseId, -1);
    if (index < 0 || index >= static_cast<int>(dayDetails.size())) {
        return HouseDayDetail{};
    }
    return dayDetails[static_cast<std::size_t>(index)];
}

// Returns the yearly averages.
YearlyAverages SimulationResult::averages() const
{
    return m_averages;
}

// Returns whether the grid had a seller and a buyer.
bool SimulationResult::validGrid() const
{
    return m_validGrid;
}

// Returns the simulated houses.
const HouseList &SimulationResult::houses() const
{
    return m_houses;
}

// Returns the simulated configuration.
const SimulationConfig &SimulationResult::config() const
{
    return m_config;
}

} // namespace NEnergy
