// SPDX-FileCopyrightText: 2026 Peter Altenbernd <peter.altenbernd@h-da.de>
// SPDX-License-Identifier: GPL-3.0-or-later
//
// Tests of the supporting classes: configuration metadata, seasons,
// formatting, map geometry, theme, house table model and localization.

#include "AppInfo.h"
#include "Formatting.h"
#include "House.h"
#include "HouseTableModel.h"
#include "Localization.h"
#include "MapGeometry.h"
#include "Resources.h"
#include "Season.h"
#include "SimulationConfig.h"
#include "Theme.h"
#include "version.h"

#include <QAbstractItemModelTester>
#include <QSignalSpy>
#include <QtTest>

#include <cmath>
#include <memory>

using namespace NEnergy;

// Support class tests.
class TestSupport : public QObject
{
    Q_OBJECT

private Q_SLOTS:
    // Registers the resources.
    void initTestCase();

    // Defaults equal the backend's CONFIG_DEFAULTS; JSON round trip.
    void configDefaultsAndJson();
    // Every parameter has metadata, keys are unique.
    void configMetadata();
    // Season boundaries of the original frontend.
    void seasons_data();
    // Checks seasonForDay().
    void seasons();
    // Day/date conversion and labels.
    void formatting();
    // House shapes match the house list and connections reach the lines.
    void mapGeometry();
    // Projection onto a segment.
    void closestPoint();
    // Pixel scaling of the style sheet.
    void themeScaling();
    // Editing the house table with validation.
    void houseTableModel();
    // Editing the individual prices in the house table.
    void houseTablePrices();
    // Editing peak power, roof tilt and orientation in the house table.
    void houseTableSolarSystem();
    // German desktop language loads the German translation.
    void localizationGerman();
    // English desktop language uses the source texts.
    void localizationEnglish();
    // Application metadata.
    void appInfo();
};

// The tests need the embedded resources.
void TestSupport::initTestCase()
{
    initResources();
}

// CONFIG_DEFAULTS of the Python backend.
void TestSupport::configDefaultsAndJson()
{
    const SimulationConfig defaults = SimulationConfig::defaults();
    QCOMPARE(defaults.installedPowerKwp, 10.0);
    QCOMPARE(defaults.performanceRatio, 0.8);
    QCOMPARE(defaults.averageProviderPrice, 0.40);
    QCOMPARE(defaults.baseGridPrice, 0.105);
    QCOMPARE(defaults.fee, 0.105);
    QCOMPARE(defaults.evConsumptionPerDay, 6.25);
    QCOMPARE(defaults.referenceTemperature, 15.0);
    QCOMPARE(defaults.feedInTariff, 0.077);

    SimulationConfig changed = defaults;
    changed.priceSensitivity = 0.9;
    const QJsonObject json = changed.toJson();
    QCOMPARE(json.size(), 17);
    QCOMPARE(json.value(QStringLiteral("price_sensitivity")).toDouble(), 0.9);
    QCOMPARE(SimulationConfig::fromJson(json), changed);
    QVERIFY(SimulationConfig::fromJson(json) != defaults);

    QJsonObject partial;
    partial.insert(QStringLiteral("fee"), 0.5);
    partial.insert(QStringLiteral("unknown"), 3.0);
    partial.insert(QStringLiteral("min_grid_price"), QStringLiteral("text"));
    const SimulationConfig parsed = SimulationConfig::fromJson(partial);
    QCOMPARE(parsed.fee, 0.5);
    QCOMPARE(parsed.minGridPrice, 0.04);
}

// 16 unique keys with value accessors.
void TestSupport::configMetadata()
{
    const std::vector<ConfigField> &fields = SimulationConfig::fields();
    QCOMPARE(fields.size(), std::size_t(17));
    QSet<QString> keys;
    SimulationConfig config;
    for (const ConfigField &field : fields) {
        keys.insert(field.jsonKey);
        QVERIFY(!field.label.isEmpty());
        QVERIFY(!field.tooltip.isEmpty());
        QVERIFY(field.minimum <= config.value(field.key));
        QVERIFY(field.maximum >= config.value(field.key));
        config.setValue(field.key, 1.5);
        QCOMPARE(config.value(field.key), 1.5);
        QCOMPARE(SimulationConfig::keyFromJson(field.jsonKey), std::optional<ConfigKey>(field.key));
        QCOMPARE(SimulationConfig::field(field.key).jsonKey, field.jsonKey);
    }
    QCOMPARE(keys.size(), 17);
    QVERIFY(!SimulationConfig::keyFromJson(QStringLiteral("nope")).has_value());
    QVERIFY(SimulationConfig::field(ConfigKey::PerformanceRatio).isPercent);
    QVERIFY(SimulationConfig::field(ConfigKey::Fee).isPrice);
}

// Boundary days.
void TestSupport::seasons_data()
{
    QTest::addColumn<int>("day");
    QTest::addColumn<QString>("season");
    QTest::newRow("1") << 1 << QStringLiteral("winter");
    QTest::newRow("45") << 45 << QStringLiteral("winter");
    QTest::newRow("46") << 46 << QStringLiteral("spring");
    QTest::newRow("131") << 131 << QStringLiteral("spring");
    QTest::newRow("132") << 132 << QStringLiteral("summer");
    QTest::newRow("249") << 249 << QStringLiteral("summer");
    QTest::newRow("250") << 250 << QStringLiteral("autumn");
    QTest::newRow("329") << 329 << QStringLiteral("autumn");
    QTest::newRow("330") << 330 << QStringLiteral("winter");
    QTest::newRow("365") << 365 << QStringLiteral("winter");
}

// Compares with the expected identifier.
void TestSupport::seasons()
{
    QFETCH(int, day);
    QFETCH(QString, season);
    QCOMPARE(seasonId(seasonForDay(day)), season);
}

// Reference year 2023, localized month names.
void TestSupport::formatting()
{
    QCOMPARE(Formatting::dateForDay(1), QDate(2023, 1, 1));
    QCOMPARE(Formatting::dateForDay(365), QDate(2023, 12, 31));
    QCOMPARE(Formatting::dateForDay(0), QDate(2023, 1, 1));
    QCOMPARE(Formatting::dayForDate(QDate(2023, 12, 7)), 341);
    QCOMPARE(Formatting::dayForDate(QDate()), 1);
    QCOMPARE(Formatting::dayForDate(QDate(2024, 12, 31)), 365);
    QCOMPARE(Formatting::dayLabel(341, QLocale(QLocale::German, QLocale::Germany)), QStringLiteral("07. Dezember"));
    QCOMPARE(Formatting::dayLabel(32, QLocale(QLocale::English, QLocale::UnitedStates)), QStringLiteral("01. February"));
    QCOMPARE(Formatting::dayLabel(341, 2026, QLocale(QLocale::German, QLocale::Germany)),
             QStringLiteral("07. Dezember 2026"));
    QCOMPARE(Formatting::dayLabel(60, 2028, QLocale(QLocale::English, QLocale::UnitedStates)),
             QStringLiteral("01. March 2028"));
    QCOMPARE(Formatting::number(1234.5, 1, QLocale(QLocale::German, QLocale::Germany)), QStringLiteral("1234,5"));
    QCOMPARE(Formatting::numberOrPlaceholder(-1.0, 2, true, QLocale::c()), QStringLiteral("-.--"));
    QCOMPARE(Formatting::numberOrPlaceholder(-1.0, 2, false, QLocale::c()), QStringLiteral("-1.00"));
    QCOMPARE(Formatting::numberOrPlaceholder(std::nan(""), 1, false, QLocale::c()), QStringLiteral("-.--"));
}

// Every default house has a shape; connections end near a power line.
void TestSupport::mapGeometry()
{
    const HouseList houses = defaultHouses();
    QCOMPARE(houses.size(), std::size_t(23));
    QCOMPARE(MapGeometry::houses().size(), houses.size());
    for (const House &house : houses) {
        const std::optional<HouseShape> shape = MapGeometry::house(house.id);
        QVERIFY2(shape.has_value(), qPrintable(house.id));
        QVERIFY(shape->width > 0.0 && shape->height > 0.0);
        const QPointF center = shape->center();
        QVERIFY(center.x() > 0.0 && center.x() < MapGeometry::Width);
        QVERIFY(center.y() > 0.0 && center.y() < MapGeometry::Height);
        const HouseConnection connection = MapGeometry::connectionFor(*shape);
        QCOMPARE(connection.from, center);
        QVERIFY(!connection.segmentId.isEmpty());
        bool nearLine = false;
        for (const LineSegment &segment : MapGeometry::powerLines()) {
            const QPointF onLine = MapGeometry::closestPointOnSegment(connection.to, segment.from, segment.to);
            if (std::hypot(onLine.x() - connection.to.x(), onLine.y() - connection.to.y()) <= 12.0 + 1e-6) {
                nearLine = true;
            }
        }
        QVERIFY2(nearLine, qPrintable(house.id));
    }
    QVERIFY(!MapGeometry::house(QStringLiteral("99")).has_value());
    QCOMPARE(MapGeometry::powerLines().size(), std::size_t(4));
    QCOMPARE(MapGeometry::roads().size(), std::size_t(4));
    const std::optional<HouseShape> house9 = MapGeometry::house(QStringLiteral("9"));
    QCOMPARE(house9->width, 106.0);
    QCOMPARE(house9->height, 121.0);
}

// Projection inside, before and after the segment.
void TestSupport::closestPoint()
{
    const QPointF a(0, 0);
    const QPointF b(10, 0);
    QCOMPARE(MapGeometry::closestPointOnSegment(QPointF(5, 7), a, b), QPointF(5, 0));
    QCOMPARE(MapGeometry::closestPointOnSegment(QPointF(-5, 7), a, b), a);
    QCOMPARE(MapGeometry::closestPointOnSegment(QPointF(25, -1), a, b), b);
    QCOMPARE(MapGeometry::closestPointOnSegment(QPointF(3, 3), a, a), a);
}

// The price font is 26 px at 100 % and 52 px at 200 %.
void TestSupport::themeScaling()
{
    QCOMPARE(Theme::px(10, 1.5), 15);
    QCOMPARE(Theme::px(0.2, 1.0), 1);
    const QString normal = Theme::styleSheet(1.0);
    const QString doubled = Theme::styleSheet(2.0);
    QVERIFY(normal.contains(QStringLiteral("font-size: 26px")));
    QVERIFY(doubled.contains(QStringLiteral("font-size: 52px")));
    QVERIFY(!normal.contains(QStringLiteral("font-size: 52px")));
    QVERIFY(doubled.contains(QStringLiteral("border-radius: 20px")));
    QVERIFY(Theme::seasonBackground(Season::Winter) != Theme::seasonBackground(Season::Summer));
    QVERIFY(Theme::pageBackground().startsWith(QLatin1Char('#')));
}

// Model behaviour incl. validation and the model tester.
void TestSupport::houseTableModel()
{
    HouseTableModel model;
    QAbstractItemModelTester tester(&model, QAbstractItemModelTester::FailureReportingMode::QtTest);
    model.setHouses(defaultHouses());
    QCOMPARE(model.rowCount(), 23);
    QCOMPARE(model.columnCount(), 11);
    QCOMPARE(model.data(model.index(0, HouseTableModel::IdColumn)).toString(), QStringLiteral("1"));
    QCOMPARE(model.data(model.index(0, HouseTableModel::SolarColumn), Qt::CheckStateRole).toInt(),
             static_cast<int>(Qt::Checked));
    QCOMPARE(model.data(model.index(0, HouseTableModel::PersonsColumn)).toInt(), 6);
    QVERIFY(model.flags(model.index(0, HouseTableModel::SolarColumn)) & Qt::ItemIsUserCheckable);
    QVERIFY(model.flags(model.index(0, HouseTableModel::EvColumn)) & Qt::ItemIsEditable);
    QVERIFY(!(model.flags(model.index(0, HouseTableModel::IdColumn)) & Qt::ItemIsEditable));

    QSignalSpy changed(&model, &QAbstractItemModel::dataChanged);
    QVERIFY(model.setData(model.index(0, HouseTableModel::SolarColumn), Qt::Unchecked, Qt::CheckStateRole));
    QVERIFY(model.setData(model.index(0, HouseTableModel::HeatPumpColumn), Qt::Checked, Qt::CheckStateRole));
    QVERIFY(model.setData(model.index(0, HouseTableModel::EvColumn), 3));
    QVERIFY(model.setData(model.index(0, HouseTableModel::PersonsColumn), 2));
    QVERIFY(!model.setData(model.index(0, HouseTableModel::PersonsColumn), 0));
    QVERIFY(!model.setData(model.index(0, HouseTableModel::EvColumn), -1));
    QVERIFY(!model.setData(model.index(0, HouseTableModel::IdColumn), QStringLiteral("x")));
    QVERIFY(!model.setData(model.index(99, HouseTableModel::EvColumn), 1));
    QCOMPARE(changed.count(), 6); // the solar change also refreshes the solar system and feed-in cells
    const House edited = model.houses().front();
    QVERIFY(!edited.hasSolar);
    QVERIFY(edited.hasHeatPump);
    QCOMPARE(edited.evCount, 3);
    QCOMPARE(edited.persons, 2);
    QCOMPARE(model.headerData(HouseTableModel::EvColumn, Qt::Horizontal).toString(), QStringLiteral("EVs"));
}

// Price columns: empty means default, sell price only with solar panels.
void TestSupport::houseTablePrices()
{
    QLocale::setDefault(QLocale::c());
    HouseTableModel model;
    QAbstractItemModelTester tester(&model, QAbstractItemModelTester::FailureReportingMode::QtTest);
    model.setHouses(defaultHouses());
    model.setDefaultProviderPrice(0.42);
    QCOMPARE(model.defaultProviderPrice(), 0.42);
    const QModelIndex provider = model.index(0, HouseTableModel::ProviderPriceColumn);
    const QModelIndex sell = model.index(0, HouseTableModel::FeedInTariffColumn);     // house 1 has solar
    const QModelIndex noSolarSell = model.index(5, HouseTableModel::FeedInTariffColumn); // house 11 has none
    QCOMPARE(model.data(provider).toString(), QStringLiteral("0.420 (default)"));
    QCOMPARE(model.data(provider, Qt::EditRole).toString(), QString());
    QCOMPARE(model.data(sell).toString(), QStringLiteral("0.0770 (default)"));
    model.setDefaultFeedInTariff(0.081);
    QCOMPARE(model.defaultFeedInTariff(), 0.081);
    QCOMPARE(model.data(sell).toString(), QStringLiteral("0.0810 (default)"));
    QCOMPARE(model.data(noSolarSell).toString(), QStringLiteral("\u2013"));
    QVERIFY(model.flags(provider) & Qt::ItemIsEditable);
    QVERIFY(model.flags(sell) & Qt::ItemIsEditable);
    QVERIFY(!(model.flags(noSolarSell) & Qt::ItemIsEditable));

    QVERIFY(model.setData(provider, QStringLiteral("0,35")));
    QCOMPARE(model.houses().front().providerPrice, std::optional<double>(0.35));
    QCOMPARE(model.data(provider).toString(), QStringLiteral("0.350"));
    QVERIFY(model.setData(sell, QStringLiteral("0.08 €/kWh")));
    QCOMPARE(model.houses().front().feedInTariff, std::optional<double>(0.08));
    QVERIFY(!model.setData(sell, QStringLiteral("abc")));
    QVERIFY(!model.setData(sell, QStringLiteral("-1")));
    QVERIFY(!model.setData(sell, QStringLiteral("11")));
    QVERIFY(!model.setData(noSolarSell, QStringLiteral("0.1")));
    QVERIFY(model.setData(provider, QString()));
    QVERIFY(!model.houses().front().providerPrice.has_value());

    std::optional<double> parsed;
    QVERIFY(HouseTableModel::parsePrice(QStringLiteral(" 0.5 "), parsed));
    QCOMPARE(parsed, std::optional<double>(0.5));
    QVERIFY(HouseTableModel::parsePrice(QStringLiteral(""), parsed));
    QVERIFY(!parsed.has_value());
    QCOMPARE(model.headerData(HouseTableModel::ProviderPriceColumn, Qt::Horizontal).toString(),
             QStringLiteral("Provider Price (€/kWh)"));

    // House JSON may carry individual prices.
    const HouseList fromJson = housesFromJson(QByteArrayLiteral(
        "[{\"id\":\"x\",\"solar_p\":1,\"people\":2,\"heat_pump\":0,\"ev\":0,"
        "\"provider_price\":0.33,\"feed_in_tariff\":0.1}]"));
    QCOMPARE(fromJson.size(), std::size_t(1));
    QCOMPARE(fromJson.front().providerPrice, std::optional<double>(0.33));
    QCOMPARE(fromJson.front().feedInTariff, std::optional<double>(0.1));
}

// Defaults, editing, validation and the derived yield factor.
void TestSupport::houseTableSolarSystem()
{
    QLocale::setDefault(QLocale::c());
    HouseTableModel model;
    QAbstractItemModelTester tester(&model, QAbstractItemModelTester::FailureReportingMode::QtTest);
    model.setHouses(defaultHouses());
    model.setDefaultPeakPower(10.0);
    QCOMPARE(model.defaultPeakPower(), 10.0);
    const QModelIndex peak = model.index(0, HouseTableModel::PeakPowerColumn); // house 1 (solar)
    const QModelIndex tilt = model.index(0, HouseTableModel::RoofTiltColumn);
    const QModelIndex orientation = model.index(0, HouseTableModel::OrientationColumn);
    const QModelIndex yield = model.index(0, HouseTableModel::YieldFactorColumn);
    const QModelIndex noSolarTilt = model.index(5, HouseTableModel::RoofTiltColumn); // house 11
    QCOMPARE(model.data(peak).toString(), QStringLiteral("10.0 (default)"));
    QCOMPARE(model.data(tilt).toString(), QStringLiteral("30\u00b0"));
    QCOMPARE(model.data(tilt, Qt::EditRole).toInt(), 30);
    QCOMPARE(model.data(orientation).toString(), QStringLiteral("South"));
    QCOMPARE(model.data(orientation, Qt::EditRole).toString(), QStringLiteral("S"));
    QCOMPARE(model.data(yield).toString(), QStringLiteral("100.0 %"));
    QCOMPARE(model.data(noSolarTilt).toString(), QStringLiteral("\u2013"));
    QVERIFY(model.flags(peak) & Qt::ItemIsEditable);
    QVERIFY(!(model.flags(yield) & Qt::ItemIsEditable));
    QVERIFY(!(model.flags(noSolarTilt) & Qt::ItemIsEditable));

    QVERIFY(model.setData(peak, QStringLiteral("6,5 kWp")));
    QCOMPARE(model.houses().front().peakPower, std::optional<double>(6.5));
    QVERIFY(model.setData(tilt, 15));
    QVERIFY(model.setData(orientation, QStringLiteral("E")));
    QCOMPARE(model.houses().front().roofTilt, 15.0);
    QCOMPARE(model.houses().front().orientation, Orientation::East);
    QCOMPARE(model.data(yield).toString(), QStringLiteral("85.5 %"));
    QVERIFY(!model.setData(tilt, 91));
    QVERIFY(!model.setData(tilt, -1));
    QVERIFY(!model.setData(orientation, QStringLiteral("Up")));
    QVERIFY(!model.setData(peak, QStringLiteral("2000")));
    QVERIFY(!model.setData(noSolarTilt, 20));
    QVERIFY(model.setData(peak, QString()));
    QVERIFY(!model.houses().front().peakPower.has_value());
    QCOMPARE(model.headerData(HouseTableModel::OrientationColumn, Qt::Horizontal).toString(),
             QStringLiteral("Orientation"));

    std::optional<double> number;
    QVERIFY(HouseTableModel::parseOptionalNumber(QStringLiteral("12.5 kWp"), 1000.0, number));
    QCOMPARE(number, std::optional<double>(12.5));
    QVERIFY(!HouseTableModel::parseOptionalNumber(QStringLiteral("12.5"), 10.0, number));

    // houses.json may carry a solar system; missing values keep the defaults.
    const HouseList fromJson = housesFromJson(QByteArrayLiteral(
        "[{\"id\":\"a\",\"solar_p\":1,\"people\":2,\"heat_pump\":0,\"ev\":0,"
        "\"peak_power\":8.2,\"roof_tilt\":40,\"orientation\":\"SW\"},"
        "{\"id\":\"b\",\"solar_p\":1,\"people\":2,\"heat_pump\":0,\"ev\":0,\"orientation\":\"?\"}]"));
    QCOMPARE(fromJson.size(), std::size_t(2));
    QCOMPARE(fromJson[0].peakPower, std::optional<double>(8.2));
    QCOMPARE(fromJson[0].roofTilt, 40.0);
    QCOMPARE(fromJson[0].orientation, Orientation::SouthWest);
    QCOMPARE(fromJson[1].roofTilt, 30.0);
    QCOMPARE(fromJson[1].orientation, Orientation::South);
}

// de_DE -> German texts (incl. a config label).
void TestSupport::localizationGerman()
{
    Localization localization;
    QVERIFY(localization.install(QLocale(QLocale::German, QLocale::Germany)));
    QCOMPARE(localization.language(), QStringLiteral("de"));
    QCOMPARE(QCoreApplication::translate("NEnergy::HouseTableModel", "House"), QStringLiteral("Haus"));
    QCOMPARE(QCoreApplication::translate("ConfigField", "Default Peak Power"), QStringLiteral("Standard-Peak-Leistung"));
    QCOMPARE(QCoreApplication::translate("NEnergy::NotificationCenter", "Simulation finished"),
             QStringLiteral("Simulation abgeschlossen"));
}

// en_US -> no translation file, source texts are used.
void TestSupport::localizationEnglish()
{
    Localization localization;
    QVERIFY(!localization.install(QLocale(QLocale::English, QLocale::UnitedStates)));
    QCOMPARE(localization.language(), QStringLiteral("en"));
    QCOMPARE(QCoreApplication::translate("NEnergy::HouseTableModel", "House"), QStringLiteral("House"));
    QVERIFY(Localization::availableLanguages().contains(QStringLiteral("de")));
}

// Name, author and licence as required.
void TestSupport::appInfo()
{
    QCOMPARE(AppInfo::name(), QStringLiteral("NEnergy"));
    QCOMPARE(AppInfo::author(), QStringLiteral("Peter Altenbernd"));
    QCOMPARE(AppInfo::authorEmail(), QStringLiteral("peter.altenbernd@h-da.de"));
    QCOMPARE(AppInfo::license(), QStringLiteral("GPL-3.0-or-later"));
    QCOMPARE(AppInfo::version(), QStringLiteral(NENERGY_VERSION));
    QVERIFY(AppInfo::installedIconPath().startsWith(QLatin1Char('/')));
}

QTEST_GUILESS_MAIN(TestSupport)
#include "tst_support.moc"
