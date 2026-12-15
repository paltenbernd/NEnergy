// SPDX-FileCopyrightText: 2026 Peter Altenbernd <peter.altenbernd@h-da.de>
// SPDX-License-Identifier: GPL-3.0-or-later

#include "EnergyCalculator.h"

#include "PyRound.h"

namespace NEnergy {

// 1 - max(0, T - T_ref) * coefficient, but never below 0.85.
double EnergyCalculator::generationTemperatureFactor(double temperature, const SimulationConfig &config)
{
    const double factor = 1.0 - pyMax(0.0, temperature - config.referenceTemperature) * config.temperatureCoefficient;
    return pyMax(0.85, factor);
}

// (G / 100) * 3 * kWp * PR * temperature factor * yield factor for houses
// with solar panels. kWp is the house's own peak power (default: global) and
// the yield factor (orientation and roof tilt) is applied as a percentage; for
// the defaults (south, 30°) it is exactly 100 %, which keeps the results of
// the original backend.
double EnergyCalculator::currentGeneration(const House &house, double solarRadiation, double temperature,
                                           const SimulationConfig &config)
{
    if (!house.hasSolar) {
        return 0.0;
    }
    const double temperatureFactor = generationTemperatureFactor(temperature, config);
    const double yieldFactor = house.yieldFactorPercent() / 100.0;
    const double generation = solarRadiation / 100.0 * 3.0 * house.effectivePeakPower(config)
                              * config.performanceRatio * temperatureFactor * yieldFactor;
    return pyRound(generation, 1);
}

// 1 + max(0, threshold - T) * increase per degree.
double EnergyCalculator::evTemperatureFactor(double temperature, const SimulationConfig &config)
{
    return 1.0 + pyMax(0.0, config.evColdThreshold - temperature) * config.evColdIncreasePerDegree;
}

// persons * consumption per person and day.
double EnergyCalculator::personConsumption(int persons, const SimulationConfig &config)
{
    return persons * config.consumptionPerPersonPerDay;
}

// ev count * consumption per EV and day * cold factor.
double EnergyCalculator::evConsumption(int evCount, double temperature, const SimulationConfig &config)
{
    const double temperatureFactor = evTemperatureFactor(temperature, config);
    return evCount * config.evConsumptionPerDay * temperatureFactor;
}

// max(0, threshold - T) * base per degree, only with a heat pump.
double EnergyCalculator::heatPumpConsumption(bool hasHeatPump, double temperature, const SimulationConfig &config)
{
    if (!hasHeatPump) {
        return 0.0;
    }
    return pyMax(0.0, config.heatPumpThreshold - temperature) * config.heatPumpBasePerDegree;
}

// Sum of person, EV and heat pump consumption, rounded to 0.1.
double EnergyCalculator::currentConsumption(const House &house, double temperature, const SimulationConfig &config)
{
    const double persons = personConsumption(house.persons, config);
    const double ev = evConsumption(house.evCount, temperature, config);
    const double heatPump = heatPumpConsumption(house.hasHeatPump, temperature, config);
    return pyRound(persons + ev + heatPump, 1);
}

// ((comparison - reference) / reference) * 100, or 0 for a zero reference.
double EnergyCalculator::percentageDifference(double referenceValue, double comparisonValue)
{
    if (referenceValue == 0.0) {
        return 0.0;
    }
    return (comparisonValue - referenceValue) / referenceValue * 100.0;
}

// base * (1 - sensitivity * netFlow / consumption), clamped to [min, max].
double EnergyCalculator::currentPrice(double netFlow, double totalConsumption, const SimulationConfig &config)
{
    if (totalConsumption == 0.0) {
        return config.maxGridPrice;
    }
    const double priceFactor = 1.0 - config.priceSensitivity * (netFlow / totalConsumption);
    const double price = config.baseGridPrice * priceFactor;
    return pyRound(clampValue(price, config.minGridPrice, config.maxGridPrice), 2);
}

// The seller receives the plain grid price.
double EnergyCalculator::currentPriceSeller(double netFlow, double totalConsumption, const SimulationConfig &config)
{
    return currentPrice(netFlow, totalConsumption, config);
}

// The buyer pays the seller price plus the fee, rounded to 0.01.
double EnergyCalculator::currentPriceBuyer(double netFlow, double totalConsumption, const SimulationConfig &config)
{
    const double sellerPrice = currentPriceSeller(netFlow, totalConsumption, config);
    return pyRound(sellerPrice + config.fee, 2);
}

// Percentage difference current vs. average; 0 when one of them is unknown.
double EnergyCalculator::currentVsAveragePriceDifference(double currentPrice, double averagePrice)
{
    if (currentPrice == -1.0 || averagePrice == -1.0 || averagePrice == 0.0) {
        return 0.0;
    }
    return pyRound(percentageDifference(averagePrice, currentPrice), 2);
}

// Percentage difference average vs. provider price; 0 if unknown.
double EnergyCalculator::averageVsProviderPriceDifference(double averagePrice, double providerPrice)
{
    if (averagePrice == -1.0) {
        return 0.0;
    }
    return pyRound(percentageDifference(providerPrice, averagePrice), 2);
}

// Applies the generation and consumption formulas to every house.
std::vector<HouseDay> EnergyCalculator::housesForDay(const HouseList &houses, double solarRadiation,
                                                     double temperature, const SimulationConfig &config)
{
    std::vector<HouseDay> result;
    result.reserve(houses.size());
    for (const House &house : houses) {
        HouseDay houseDay;
        houseDay.house = house;
        houseDay.generation = currentGeneration(house, solarRadiation, temperature, config);
        houseDay.consumption = currentConsumption(house, temperature, config);
        result.push_back(houseDay);
    }
    return result;
}

// Port of calculate_house_savings_gains(): surplus solar energy is shared
// proportionally between all buyers with remaining demand.
std::vector<HouseSavings> EnergyCalculator::houseSavingsGains(const std::vector<HouseDay> &houses,
                                                              double sellerPrice, double buyerPrice,
                                                              const SimulationConfig &config)
{
    struct Prepared {
        const HouseDay &houseDay;
        double surplusSolar;
        double remainingDemand;
    };
    std::vector<Prepared> prepared;
    double totalSurplus = 0.0;
    double totalRemainingDemand = 0.0;
    for (const HouseDay &houseDay : houses) {
        if (!houseDay.house.partOfGrid) {
            continue;
        }
        const double surplus = pyMax(0.0, houseDay.generation - houseDay.consumption);
        const double remaining = pyMax(0.0, houseDay.consumption - houseDay.generation);
        prepared.push_back({houseDay, surplus, remaining});
    }
    // Python: sum(...) - compensated summation, see pySum().
    std::vector<double> surpluses;
    std::vector<double> remainingDemands;
    for (const Prepared &entry : prepared) {
        surpluses.push_back(entry.surplusSolar);
        remainingDemands.push_back(entry.remainingDemand);
    }
    totalSurplus = pySum(surpluses);
    totalRemainingDemand = pySum(remainingDemands);
    const double availableLocalEnergy = pyMin(totalSurplus, totalRemainingDemand);

    std::vector<HouseSavings> result;
    result.reserve(prepared.size());
    for (const Prepared &entry : prepared) {
        HouseSavings savings;
        savings.id = entry.houseDay.house.id;
        savings.hasSolar = entry.houseDay.house.hasSolar;
        savings.providerPrice = entry.houseDay.house.effectiveProviderPrice(config);
        savings.feedInTariff = entry.houseDay.house.effectiveFeedInTariff(config);
        savings.localEnergyReceived = totalRemainingDemand > 0.0
                                          ? entry.remainingDemand / totalRemainingDemand * availableLocalEnergy
                                          : 0.0;
        savings.externalEnergyNeeded = entry.remainingDemand - savings.localEnergyReceived;
        savings.normalCost = entry.houseDay.consumption * savings.providerPrice;
        savings.localGridCost = savings.localEnergyReceived * buyerPrice
                                + savings.externalEnergyNeeded * savings.providerPrice;
        if (savings.hasSolar) {
            savings.localEnergySold = totalSurplus > 0.0
                                          ? entry.surplusSolar / totalSurplus * availableLocalEnergy
                                          : 0.0;
            // Surplus the neighbourhood does not buy goes to the public grid.
            savings.feedInEnergy = pyMax(0.0, entry.surplusSolar - savings.localEnergySold);
            savings.savings = 0.0;
            // With a feed-in tariff of 0 this is exactly the original formula.
            savings.gains = pyRound(savings.localEnergySold * sellerPrice
                                        + savings.feedInEnergy * savings.feedInTariff,
                                    2);
        } else {
            savings.savings = pyRound(savings.normalCost - savings.localGridCost, 2);
            savings.gains = 0.0;
        }
        result.push_back(savings);
    }
    return result;
}

// Sums the values of all grid participants and rounds them to 0.1.
GridTotals EnergyCalculator::gridTotals(const std::vector<HouseDay> &houses)
{
    double generation = 0.0;
    double consumption = 0.0;
    for (const HouseDay &houseDay : houses) {
        if (!houseDay.house.partOfGrid) {
            continue;
        }
        generation += houseDay.generation;
        consumption += houseDay.consumption;
    }
    return GridTotals{pyRound(generation, 1), pyRound(consumption, 1)};
}

// round(generation - consumption, 1).
double EnergyCalculator::netFlow(double totalGeneration, double totalConsumption)
{
    return pyRound(totalGeneration - totalConsumption, 1);
}

// True if the grid contains at least one house with and one without solar panels.
bool EnergyCalculator::hasValidEnergyGrid(const HouseList &houses)
{
    bool hasSolarHouse = false;
    bool hasNonSolarHouse = false;
    for (const House &house : houses) {
        if (!house.partOfGrid) {
            continue;
        }
        if (house.hasSolar) {
            hasSolarHouse = true;
        } else {
            hasNonSolarHouse = true;
        }
    }
    return hasSolarHouse && hasNonSolarHouse;
}

// Combines the per-house values, totals, net flow and prices of one day.
DayGridValues EnergyCalculator::dayGridValues(const HouseList &houses, double solarRadiation, double temperature,
                                              const SimulationConfig &config)
{
    DayGridValues values;
    values.houses = housesForDay(houses, solarRadiation, temperature, config);
    values.totals = gridTotals(values.houses);
    values.netFlow = netFlow(values.totals.totalGeneration, values.totals.totalConsumption);
    values.sellerPrice = currentPriceSeller(values.netFlow, values.totals.totalConsumption, config);
    values.buyerPrice = currentPriceBuyer(values.netFlow, values.totals.totalConsumption, config);
    return values;
}

} // namespace NEnergy
