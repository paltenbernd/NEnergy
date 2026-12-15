// SPDX-FileCopyrightText: 2026 Peter Altenbernd <peter.altenbernd@h-da.de>
// SPDX-License-Identifier: GPL-3.0-or-later

#pragma once

#include "House.h"
#include "SimulationConfig.h"

#include <QString>

#include <vector>

namespace NEnergy {

// A house together with its generation and consumption on one day
// (calculate_houses_for_day in the Python backend).
struct HouseDay {
    House house;
    double generation = 0.0;  // kWh, rounded to 0.1
    double consumption = 0.0; // kWh, rounded to 0.1
};

// Daily savings and gains of a house that takes part in the grid
// (calculate_house_savings_gains in the Python backend).
struct HouseSavings {
    QString id;
    bool hasSolar = false;
    double providerPrice = 0.0;     // provider price that applied to the house
    double feedInTariff = 0.0;      // feed-in tariff that applied to the house
    double localEnergySold = 0.0;   // kWh sold to the neighbourhood
    double feedInEnergy = 0.0;      // kWh fed into the public grid
    double localEnergyReceived = 0.0;
    double externalEnergyNeeded = 0.0;
    double normalCost = 0.0;
    double localGridCost = 0.0;
    double savings = 0.0; // €, rounded to 0.01 (houses without solar)
    double gains = 0.0;   // €, rounded to 0.01 (houses with solar)
};

// Totals of all grid participants on one day.
struct GridTotals {
    double totalGeneration = 0.0;
    double totalConsumption = 0.0;
};

// Everything the backend derives for one day (calculate_day_grid_values).
struct DayGridValues {
    std::vector<HouseDay> houses;
    GridTotals totals;
    double netFlow = 0.0;
    double sellerPrice = 0.0;
    double buyerPrice = 0.0;
};

// Faithful C++ port of the calculation modules of the original Python
// backend (houses, grid and price calculations). All functions are pure.
class EnergyCalculator
{
public:
    // --- Generation (generation_calculations.py) ---------------------------

    // Temperature dependent efficiency factor of the solar panels (>= 0.85).
    static double generationTemperatureFactor(double temperature, const SimulationConfig &config);

    // Daily solar generation of a house in kWh, rounded to 0.1; uses the
    // house's peak power and the yield factor of orientation and roof tilt.
    static double currentGeneration(const House &house, double solarRadiation, double temperature,
                                    const SimulationConfig &config);

    // --- Consumption (consumption_calculations.py) -------------------------

    // Factor by which cold weather increases the EV consumption.
    static double evTemperatureFactor(double temperature, const SimulationConfig &config);

    // Consumption caused by the inhabitants of a house.
    static double personConsumption(int persons, const SimulationConfig &config);

    // Consumption caused by the electric vehicles of a house.
    static double evConsumption(int evCount, double temperature, const SimulationConfig &config);

    // Consumption caused by a heat pump below the heating threshold.
    static double heatPumpConsumption(bool hasHeatPump, double temperature, const SimulationConfig &config);

    // Total daily consumption of a house in kWh, rounded to 0.1.
    static double currentConsumption(const House &house, double temperature, const SimulationConfig &config);

    // --- Prices (price_calculations.py, helper_calculations.py) ------------

    // Relative difference of comparisonValue to referenceValue in percent.
    static double percentageDifference(double referenceValue, double comparisonValue);

    // Local grid price depending on surplus or shortage, clamped and rounded.
    static double currentPrice(double netFlow, double totalConsumption, const SimulationConfig &config);

    // Price that sellers (houses with solar panels) receive.
    static double currentPriceSeller(double netFlow, double totalConsumption, const SimulationConfig &config);

    // Price that buyers pay (seller price plus the grid fee).
    static double currentPriceBuyer(double netFlow, double totalConsumption, const SimulationConfig &config);

    // Difference of the current price to the yearly average in percent.
    static double currentVsAveragePriceDifference(double currentPrice, double averagePrice);

    // Difference of the yearly average price to the provider price in percent.
    static double averageVsProviderPriceDifference(double averagePrice, double providerPrice);

    // --- Houses (house_calculations.py) --------------------------------------

    // Calculates generation and consumption of every house for one day.
    static std::vector<HouseDay> housesForDay(const HouseList &houses, double solarRadiation,
                                              double temperature, const SimulationConfig &config);

    // Splits the local energy between grid participants and derives the
    // savings (buyers) and gains (sellers) of each participant. Buyers use
    // their own provider price (default: the global one). Sellers receive the
    // global grid seller price for energy sold in the neighbourhood and their
    // feed-in tariff (default: the global EEG tariff) for the rest of their
    // surplus, which is fed into the public grid.
    static std::vector<HouseSavings> houseSavingsGains(const std::vector<HouseDay> &houses,
                                                       double sellerPrice, double buyerPrice,
                                                       const SimulationConfig &config);

    // --- Grid (grid_calculations.py, helper_calculation.py) ----------------

    // Sums generation and consumption of the grid participants.
    static GridTotals gridTotals(const std::vector<HouseDay> &houses);

    // Generation minus consumption, rounded to 0.1.
    static double netFlow(double totalGeneration, double totalConsumption);

    // A grid is valid if it has at least one seller and one buyer.
    static bool hasValidEnergyGrid(const HouseList &houses);

    // Calculates all values of one day.
    static DayGridValues dayGridValues(const HouseList &houses, double solarRadiation, double temperature,
                                       const SimulationConfig &config);
};

} // namespace NEnergy
