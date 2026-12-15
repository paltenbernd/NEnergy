// SPDX-FileCopyrightText: 2026 Peter Altenbernd <peter.altenbernd@h-da.de>
// SPDX-License-Identifier: GPL-3.0-or-later
//
// Unit tests of the ported formulas. All expected values were produced with
// the original Python backend.

#include "EnergyCalculator.h"
#include "PyRound.h"
#include "SolarOrientation.h"

#include <QSet>
#include <QtTest>

#include <cmath>

using namespace NEnergy;

// Tests of EnergyCalculator and the Python compatible rounding.
class TestCalculations : public QObject
{
    Q_OBJECT

private Q_SLOTS:
    // Provides values whose Python round() result is known.
    void pyRoundMatchesPython_data();
    // pyRound() must return exactly what Python's round() returns.
    void pyRoundMatchesPython();
    // Clamp and the Python min/max helpers.
    void clampAndMinMax();
    // pySum() reproduces Python 3.12's compensated float summation.
    void pySumMatchesPython();
    // Generation incl. temperature factor and its lower bound.
    void generation();
    // Houses without solar panels generate nothing.
    void generationWithoutSolar();
    // Own peak power and the yield factor scale the generation.
    void generationPerHouseSolarSystem();
    // Yield table: reference values, symmetry, interpolation and clamping.
    void yieldFactorTable();
    // Orientation codes, names and deviations.
    void orientationCodes();
    // Consumption of persons, EVs (cold factor) and heat pump.
    void consumption();
    // Price formula, clamping and the zero-consumption special case.
    void prices();
    // Percentage differences incl. the -1 markers.
    void priceDifferences();
    // Sharing of surplus energy between grid participants.
    void savingsAndGains();
    // Individual provider and selling prices replace the global values.
    void perHousePrices();
    // Totals ignore houses outside of the grid.
    void gridTotalsIgnoreOptedOutHouses();
    // A grid needs at least one seller and one buyer.
    void validGrid();

private:
    // Returns the configuration of the original backend (feed-in tariff 0).
    static SimulationConfig pythonConfig();
};

// Python reference: round(v, d).
void TestCalculations::pyRoundMatchesPython_data()
{
    QTest::addColumn<double>("value");
    QTest::addColumn<int>("digits");
    QTest::addColumn<double>("expected");
    QTest::newRow("tie to even down") << 0.125 << 2 << 0.12;
    QTest::newRow("tie to even up") << 0.375 << 2 << 0.38;
    QTest::newRow("binary below tie") << 2.675 << 2 << 2.67;
    QTest::newRow("1.25") << 1.25 << 1 << 1.2;
    QTest::newRow("1.35") << 1.35 << 1 << 1.4;
    QTest::newRow("negative") << -0.05 << 1 << -0.1;
    QTest::newRow("zero digits") << 2.5 << 0 << 2.0;
    QTest::newRow("0.045") << 0.045 << 2 << 0.04;
    QTest::newRow("long") << 123.456789 << 1 << 123.5;
}

// Compares bit-exact.
void TestCalculations::pyRoundMatchesPython()
{
    QFETCH(double, value);
    QFETCH(int, digits);
    QFETCH(double, expected);
    QCOMPARE(pyRound(value, digits), expected);
}

// clampValue/pyMin/pyMax.
void TestCalculations::clampAndMinMax()
{
    QCOMPARE(clampValue(0.5, 0.04, 0.4), 0.4);
    QCOMPARE(clampValue(0.01, 0.04, 0.4), 0.04);
    QCOMPARE(clampValue(0.2, 0.04, 0.4), 0.2);
    QCOMPARE(pyMax(0.0, -3.0), 0.0);
    QCOMPARE(pyMin(2.0, 5.0), 2.0);
}

// Python >= 3.12: sum([0.1] * 10) == 1.0 and sum([1e16, 1.0, -1e16]) == 1.0,
// whereas naive addition yields 0.9999999999999999 and 0.0.
void TestCalculations::pySumMatchesPython()
{
    QCOMPARE(pySum(std::vector<double>(10, 0.1)), 1.0);
    QCOMPARE(pySum({1e16, 1.0, -1e16}), 1.0);
    QCOMPARE(pySum({}), 0.0);
    QCOMPARE(pySum({2.5, -1.25}), 1.25);
}

// Python: generation(150 W/m², 25 °C) = 34.6, (80, 10) = 19.2, (300, 60) = 61.2.
void TestCalculations::generation()
{
    const SimulationConfig config;
    House house;
    house.hasSolar = true;
    QCOMPARE(EnergyCalculator::currentGeneration(house, 150.0, 25.0, config), 34.6);
    QCOMPARE(EnergyCalculator::currentGeneration(house, 80.0, 10.0, config), 19.2);
    QCOMPARE(EnergyCalculator::currentGeneration(house, 300.0, 60.0, config), 61.2);
    QCOMPARE(EnergyCalculator::generationTemperatureFactor(60.0, config), 0.85);
    QCOMPARE(EnergyCalculator::generationTemperatureFactor(10.0, config), 1.0);
}

// No solar panel -> 0 kWh.
void TestCalculations::generationWithoutSolar()
{
    House house;
    house.hasSolar = false;
    QCOMPARE(EnergyCalculator::currentGeneration(house, 500.0, 20.0, SimulationConfig{}), 0.0);
}

// 10 kWp at 150 W/m² and 25 °C gives 34.56 kWh (34.6 rounded): 5 kWp gives
// 17.28 -> 17.3, east at 30° (83 %) gives 28.6848 -> 28.7; south at 30° keeps
// the original result exactly.
void TestCalculations::generationPerHouseSolarSystem()
{
    const SimulationConfig config;
    House house;
    house.hasSolar = true;
    QCOMPARE(house.roofTilt, 30.0);
    QCOMPARE(house.orientation, Orientation::South);
    QCOMPARE(house.yieldFactorPercent(), 100.0);
    QCOMPARE(EnergyCalculator::currentGeneration(house, 150.0, 25.0, config), 34.6);
    house.peakPower = 5.0;
    QCOMPARE(house.effectivePeakPower(config), 5.0);
    QCOMPARE(EnergyCalculator::currentGeneration(house, 150.0, 25.0, config), 17.3);
    house.peakPower.reset();
    QCOMPARE(house.effectivePeakPower(config), 10.0);
    house.orientation = Orientation::East;
    QCOMPARE(house.yieldFactorPercent(), 83.0);
    QCOMPARE(EnergyCalculator::currentGeneration(house, 150.0, 25.0, config), 28.7);
    house.orientation = Orientation::North;
    house.roofTilt = 90.0;
    QCOMPARE(house.yieldFactorPercent(), 25.0);
    QCOMPARE(EnergyCalculator::currentGeneration(house, 150.0, 25.0, config), 8.6);
}

// Values from the table, interpolation between the 10° rows.
void TestCalculations::yieldFactorTable()
{
    QCOMPARE(SolarOrientation::yieldFactorPercent(Orientation::South, 30.0), 100.0);
    QCOMPARE(SolarOrientation::yieldFactorPercent(Orientation::South, 35.0), 100.0);
    QCOMPARE(SolarOrientation::yieldFactorPercent(Orientation::South, 45.0), 98.0);
    QCOMPARE(SolarOrientation::yieldFactorPercent(Orientation::South, 0.0), 87.0);
    QCOMPARE(SolarOrientation::yieldFactorPercent(Orientation::North, 0.0), 87.0);
    QCOMPARE(SolarOrientation::yieldFactorPercent(Orientation::SouthEast, 30.0), 96.0);
    QCOMPARE(SolarOrientation::yieldFactorPercent(Orientation::East, 15.0), 85.5);
    QCOMPARE(SolarOrientation::yieldFactorPercent(Orientation::NorthWest, 30.0), 69.0);
    QCOMPARE(SolarOrientation::yieldFactorPercent(Orientation::North, 90.0), 25.0);
    QCOMPARE(SolarOrientation::yieldFactorPercent(Orientation::South, -10.0), 87.0);
    QCOMPARE(SolarOrientation::yieldFactorPercent(Orientation::South, 120.0), 66.0);
    QCOMPARE(SolarOrientation::yieldFactorPercent(Orientation::South, std::nan("")), 100.0);
    // East and west, south-east and south-west, ... are symmetric.
    for (double tilt = 0.0; tilt <= 90.0; tilt += 5.0) {
        QCOMPARE(SolarOrientation::yieldFactorPercent(Orientation::East, tilt),
                 SolarOrientation::yieldFactorPercent(Orientation::West, tilt));
        QCOMPARE(SolarOrientation::yieldFactorPercent(Orientation::SouthEast, tilt),
                 SolarOrientation::yieldFactorPercent(Orientation::SouthWest, tilt));
        QCOMPARE(SolarOrientation::yieldFactorPercent(Orientation::NorthEast, tilt),
                 SolarOrientation::yieldFactorPercent(Orientation::NorthWest, tilt));
        // South is never worse than any other direction.
        for (const Orientation orientation : SolarOrientation::all()) {
            QVERIFY(SolarOrientation::yieldFactorPercent(Orientation::South, tilt)
                    >= SolarOrientation::yieldFactorPercent(orientation, tilt));
        }
    }
}

// Eight orientations with unique codes that survive a round trip.
void TestCalculations::orientationCodes()
{
    QCOMPARE(SolarOrientation::all().size(), std::size_t(8));
    QSet<QString> codes;
    for (const Orientation orientation : SolarOrientation::all()) {
        const QString code = SolarOrientation::code(orientation);
        codes.insert(code);
        QCOMPARE(SolarOrientation::fromCode(code), std::optional<Orientation>(orientation));
        QVERIFY(!SolarOrientation::sourceName(orientation).isEmpty());
        QVERIFY(!SolarOrientation::displayName(orientation).isEmpty());
    }
    QCOMPARE(codes.size(), 8);
    QCOMPARE(SolarOrientation::fromCode(QStringLiteral(" se ")), std::optional<Orientation>(Orientation::SouthEast));
    QVERIFY(!SolarOrientation::fromCode(QStringLiteral("X")).has_value());
    QCOMPARE(SolarOrientation::deviationFromSouth(Orientation::NorthEast), 135);
    QCOMPARE(SolarOrientation::sourceName(Orientation::SouthWest), QStringLiteral("South-west"));
}

// Python: 3 persons, 2 EVs, heat pump at -2 °C = 43.3; 1 person at 20 °C = 4.1.
void TestCalculations::consumption()
{
    const SimulationConfig config;
    House family;
    family.persons = 3;
    family.evCount = 2;
    family.hasHeatPump = true;
    QCOMPARE(EnergyCalculator::currentConsumption(family, -2.0, config), 43.3);
    House single;
    single.persons = 1;
    QCOMPARE(EnergyCalculator::currentConsumption(single, 20.0, config), 4.1);
    QCOMPARE(EnergyCalculator::heatPumpConsumption(false, -10.0, config), 0.0);
    QCOMPARE(EnergyCalculator::heatPumpConsumption(true, 20.0, config), 0.0);
    QVERIFY(std::abs(EnergyCalculator::evTemperatureFactor(0.0, config) - 1.3) < 1e-12);
}

// Python: price(-50, 200) = 0.12, (100, 100) = 0.05, (5, 0) = 0.4, buyer(-50, 200) = 0.22.
void TestCalculations::prices()
{
    const SimulationConfig config;
    QCOMPARE(EnergyCalculator::currentPrice(-50.0, 200.0, config), 0.12);
    QCOMPARE(EnergyCalculator::currentPrice(100.0, 100.0, config), 0.05);
    QCOMPARE(EnergyCalculator::currentPrice(5.0, 0.0, config), 0.4);
    QCOMPARE(EnergyCalculator::currentPrice(-1000.0, 100.0, config), 0.4);
    QCOMPARE(EnergyCalculator::currentPriceBuyer(-50.0, 200.0, config), 0.22);
    QCOMPARE(EnergyCalculator::currentPriceSeller(-50.0, 200.0, config), 0.12);
}

// Python: (0.13 vs 0.12) = 8.33, provider(0.23) = -42.5, unknown -> 0.
void TestCalculations::priceDifferences()
{
    const SimulationConfig config;
    QCOMPARE(EnergyCalculator::currentVsAveragePriceDifference(0.13, 0.12), 8.33);
    QCOMPARE(EnergyCalculator::averageVsProviderPriceDifference(0.23, config.averageProviderPrice), -42.5);
    QCOMPARE(EnergyCalculator::currentVsAveragePriceDifference(-1.0, 0.1), 0.0);
    QCOMPARE(EnergyCalculator::currentVsAveragePriceDifference(0.1, 0.0), 0.0);
    QCOMPARE(EnergyCalculator::averageVsProviderPriceDifference(-1.0, config.averageProviderPrice), 0.0);
    QCOMPARE(EnergyCalculator::averageVsProviderPriceDifference(0.23, 0.46), -50.0);
    QCOMPARE(EnergyCalculator::percentageDifference(0.0, 5.0), 0.0);
}

// Python: seller a gains 1.92, buyers b/c save 2.04/0.68, d is opted out.
void TestCalculations::savingsAndGains()
{
    std::vector<HouseDay> days(4);
    days[0].house.id = QStringLiteral("a");
    days[0].house.hasSolar = true;
    days[0].house.partOfGrid = true;
    days[0].generation = 30.0;
    days[0].consumption = 10.0;
    days[1].house.id = QStringLiteral("b");
    days[1].house.partOfGrid = true;
    days[1].consumption = 12.0;
    days[2].house.id = QStringLiteral("c");
    days[2].house.partOfGrid = true;
    days[2].consumption = 4.0;
    days[3].house.id = QStringLiteral("d");
    days[3].consumption = 9.0;

    const std::vector<HouseSavings> result =
        EnergyCalculator::houseSavingsGains(days, 0.12, 0.23, pythonConfig());
    QCOMPARE(result.size(), std::size_t(3));
    QCOMPARE(result[0].id, QStringLiteral("a"));
    QCOMPARE(result[0].gains, 1.92);
    QCOMPARE(result[0].savings, 0.0);
    QCOMPARE(result[1].savings, 2.04);
    QCOMPARE(result[1].localEnergyReceived, 12.0);
    QCOMPARE(result[2].savings, 0.68);
}

// Same neighbourhood as savingsAndGains(), but b pays 0.30 €/kWh to its
// provider and a has a feed-in tariff of 0.10 €/kWh: a sells 16 kWh to the
// neighbourhood at the global seller price and feeds the remaining 4 kWh into
// the public grid: 16 * 0.12 + 4 * 0.10 = 2.32 €. b saves
// 12 * 0.30 - 12 * 0.23 = 0.84 €, c keeps the default provider price (0.68 €).
void TestCalculations::perHousePrices()
{
    std::vector<HouseDay> days(3);
    days[0].house.id = QStringLiteral("a");
    days[0].house.hasSolar = true;
    days[0].house.partOfGrid = true;
    days[0].house.feedInTariff = 0.10;
    days[0].generation = 30.0;
    days[0].consumption = 10.0;
    days[1].house.id = QStringLiteral("b");
    days[1].house.partOfGrid = true;
    days[1].house.providerPrice = 0.30;
    days[1].consumption = 12.0;
    days[2].house.id = QStringLiteral("c");
    days[2].house.partOfGrid = true;
    days[2].consumption = 4.0;

    const SimulationConfig config;
    const std::vector<HouseSavings> result = EnergyCalculator::houseSavingsGains(days, 0.12, 0.23, config);
    QCOMPARE(result.size(), std::size_t(3));
    QCOMPARE(result[0].feedInTariff, 0.10);
    QCOMPARE(result[0].localEnergySold, 16.0);
    QCOMPARE(result[0].feedInEnergy, 4.0);
    QCOMPARE(result[0].gains, 2.32);
    QCOMPARE(result[1].providerPrice, 0.30);
    QCOMPARE(result[1].savings, 0.84);
    QCOMPARE(result[2].providerPrice, 0.40);
    QCOMPARE(result[2].savings, 0.68);

    // Without an own tariff the global EEG tariff (0.077 €/kWh) applies:
    // 16 * 0.12 + 4 * 0.077 = 2.228 -> 2.23 €.
    days[0].house.feedInTariff.reset();
    const std::vector<HouseSavings> withDefault = EnergyCalculator::houseSavingsGains(days, 0.12, 0.23, config);
    QCOMPARE(withDefault[0].feedInTariff, 0.077);
    QCOMPARE(withDefault[0].gains, 2.23);

    // With a feed-in tariff of 0 the result is the original one (1.92 €).
    const std::vector<HouseSavings> original = EnergyCalculator::houseSavingsGains(days, 0.12, 0.23, pythonConfig());
    QCOMPARE(original[0].gains, 1.92);

    House house;
    QCOMPARE(house.effectiveProviderPrice(config), 0.40);
    QCOMPARE(house.effectiveFeedInTariff(config), 0.077);
    house.providerPrice = 0.5;
    house.feedInTariff = 0.07;
    QCOMPARE(house.effectiveProviderPrice(config), 0.5);
    QCOMPARE(house.effectiveFeedInTariff(config), 0.07);
}

// Configuration of the original Python backend (no feed-in tariff).
SimulationConfig TestCalculations::pythonConfig()
{
    SimulationConfig config;
    config.feedInTariff = 0.0;
    return config;
}

// Only grid participants are summed.
void TestCalculations::gridTotalsIgnoreOptedOutHouses()
{
    std::vector<HouseDay> days(2);
    days[0].house.partOfGrid = true;
    days[0].generation = 1.25;
    days[0].consumption = 3.0;
    days[1].house.partOfGrid = false;
    days[1].generation = 100.0;
    days[1].consumption = 100.0;
    const GridTotals totals = EnergyCalculator::gridTotals(days);
    QCOMPARE(totals.totalGeneration, 1.2);
    QCOMPARE(totals.totalConsumption, 3.0);
    QCOMPARE(EnergyCalculator::netFlow(totals.totalGeneration, totals.totalConsumption), -1.8);
}

// Seller and buyer are required.
void TestCalculations::validGrid()
{
    House seller;
    seller.hasSolar = true;
    seller.partOfGrid = true;
    House buyer;
    buyer.partOfGrid = true;
    House outsider;
    outsider.hasSolar = true;
    QVERIFY(EnergyCalculator::hasValidEnergyGrid({seller, buyer}));
    QVERIFY(!EnergyCalculator::hasValidEnergyGrid({seller}));
    QVERIFY(!EnergyCalculator::hasValidEnergyGrid({buyer, outsider}));
    QVERIFY(!EnergyCalculator::hasValidEnergyGrid({}));
}

QTEST_GUILESS_MAIN(TestCalculations)
#include "tst_calculations.moc"
