// SPDX-FileCopyrightText: 2026 Peter Altenbernd <peter.altenbernd@h-da.de>
// SPDX-License-Identifier: GPL-3.0-or-later
//
// Tests of the SQLite house repository, the persistent settings and the
// application model that combines both.

#include "AppSettings.h"
#include "SettingsDocument.h"
#include "version.h"
#include "EnergyModel.h"
#include "HouseRepository.h"
#include "Resources.h"

#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonParseError>
#include <QRegularExpression>
#include <QSignalSpy>
#include <QSqlDatabase>
#include <QSqlQuery>
#include <QTemporaryDir>
#include <QtTest>

#include <memory>

using namespace NEnergy;

// Persistence related tests.
class TestPersistence : public QObject
{
    Q_OBJECT

private Q_SLOTS:
    // Registers the resources and isolates QStandardPaths.
    void initTestCase();
    // Creates a fresh temporary directory per test.
    void init();
    // Releases the temporary directory.
    void cleanup();

    // A new database is filled with the 23 default houses in file order.
    void repositoryCreatesDefaults();
    // Grid flags can be changed per house and for all houses.
    void repositoryGridFlags();
    // Equipment updates are validated and persisted across connections.
    void repositoryUpdatesPersist();
    // Reset restores the equipment but keeps the grid flags.
    void repositoryResetKeepsGridFlags();
    // An unwritable location is reported as an error.
    void repositoryOpenFailure();
    // Individual prices are stored, NULL means default, negatives are rejected.
    void repositoryPrices();
    // Databases of the original backend get the new price columns.
    void repositoryMigratesOldSchema();
    // Databases of version 1.1.0 (column sell_price) get the feed-in tariff.
    void repositoryMigratesVersion110();
    // Peak power, roof tilt and orientation are stored and validated.
    void repositorySolarSystem();

    // View preferences, defaults and the last settings file.
    void settingsViewValues();
    // The preference file is a JSON document with groups.
    void settingsJsonLayout();
    // Groups of earlier versions are dropped from the preference file.
    void settingsDropsOutdatedGroups();
    // Invalid JSON or wrong value types give the defaults.
    void settingsInvalidJson();
    // Preferences can live in memory only (storage interface for web builds).
    void settingsMemoryStorage();

    // Settings file: defaults, round trip and file layout.
    void documentRoundTrip();
    // Settings file: wrong files are rejected, invalid values keep defaults.
    void documentValidation();
    // Houses as JSON: writing, reading, null and invalid values.
    void houseJson();
    // Loading a settings file sets equipment and grid membership.
    void modelLoadSettings();

    // Toggling houses recomputes the simulation.
    void modelToggleRecomputes();
    // Applying settings stores parameters and equipment.
    void modelApplySettings();
    // Default houses keep the current grid participation.
    void modelDefaultHousesKeepGridFlags();

private:
    // Creates and opens a repository inside the temporary directory.
    std::unique_ptr<HouseRepository> openRepository() const;

    std::unique_ptr<QTemporaryDir> m_dir;
};

// Resources contain houses.json and the weather data.
void TestPersistence::initTestCase()
{
    initResources();
    QStandardPaths::setTestModeEnabled(true);
}

// Every test gets its own directory.
void TestPersistence::init()
{
    m_dir = std::make_unique<QTemporaryDir>();
    QVERIFY(m_dir->isValid());
}

// Deletes the directory.
void TestPersistence::cleanup()
{
    m_dir.reset();
}

// Repository on houses.db in the temporary directory.
std::unique_ptr<HouseRepository> TestPersistence::openRepository() const
{
    std::unique_ptr<HouseRepository> repository =
        std::make_unique<HouseRepository>(m_dir->filePath(QStringLiteral("sub/houses.db")), defaultHouses());
    if (!repository->open()) {
        return nullptr;
    }
    return repository;
}

// 23 houses, nobody in the grid, same order as houses.json.
void TestPersistence::repositoryCreatesDefaults()
{
    std::unique_ptr<HouseRepository> repository = openRepository();
    QVERIFY(repository);
    QVERIFY(repository->isOpen());
    const HouseList houses = repository->houses();
    QCOMPARE(houses.size(), std::size_t(23));
    QCOMPARE(houses.front().id, QStringLiteral("1"));
    QCOMPARE(houses.back().id, QStringLiteral("27"));
    QCOMPARE(houses[3].id, QStringLiteral("7"));
    QCOMPARE(houses[3].evCount, 2);
    QCOMPARE(houses[6].persons, 12);
    for (const House &house : houses) {
        QVERIFY(!house.partOfGrid);
    }
}

// setInGrid / setAllInGrid; unknown ids fail like the backend's 404.
void TestPersistence::repositoryGridFlags()
{
    std::unique_ptr<HouseRepository> repository = openRepository();
    QVERIFY(repository);
    QVERIFY(repository->setInGrid(QStringLiteral("20A"), true));
    QVERIFY(!repository->setInGrid(QStringLiteral("unknown"), true));
    HouseList houses = repository->houses();
    QVERIFY(houses[static_cast<std::size_t>(indexOfHouse(houses, QStringLiteral("20A")))].partOfGrid);
    QVERIFY(!houses[0].partOfGrid);
    QVERIFY(repository->setAllInGrid(true));
    for (const House &house : repository->houses()) {
        QVERIFY(house.partOfGrid);
    }
    QVERIFY(repository->setAllInGrid(false));
    for (const House &house : repository->houses()) {
        QVERIFY(!house.partOfGrid);
    }
}

// updateHouse writes all columns; a second repository sees the change.
void TestPersistence::repositoryUpdatesPersist()
{
    {
        std::unique_ptr<HouseRepository> repository = openRepository();
        QVERIFY(repository);
        House house = repository->houses().front();
        house.hasHeatPump = true;
        house.evCount = 3;
        house.persons = 2;
        house.hasSolar = false;
        QVERIFY(repository->updateHouse(house));
        House invalid = house;
        invalid.persons = -1;
        QVERIFY(!repository->updateHouse(invalid));
        House unknown = house;
        unknown.id = QStringLiteral("x");
        QVERIFY(!repository->updateHouse(unknown));
    }
    std::unique_ptr<HouseRepository> reopened = openRepository();
    QVERIFY(reopened);
    const House stored = reopened->houses().front();
    QVERIFY(stored.hasHeatPump);
    QVERIFY(!stored.hasSolar);
    QCOMPARE(stored.evCount, 3);
    QCOMPARE(stored.persons, 2);
}

// Equipment back to defaults, grid flags untouched.
void TestPersistence::repositoryResetKeepsGridFlags()
{
    std::unique_ptr<HouseRepository> repository = openRepository();
    QVERIFY(repository);
    House house = repository->houses().front();
    house.persons = 1;
    QVERIFY(repository->updateHouse(house));
    QVERIFY(repository->setInGrid(house.id, true));
    QVERIFY(repository->resetToDefaults());
    const House reset = repository->houses().front();
    QCOMPARE(reset.persons, 6);
    QVERIFY(reset.partOfGrid);
}

// A database path below a file cannot be created.
void TestPersistence::repositoryOpenFailure()
{
    QFile blocker(m_dir->filePath(QStringLiteral("file")));
    QVERIFY(blocker.open(QIODevice::WriteOnly));
    blocker.close();
    HouseRepository repository(m_dir->filePath(QStringLiteral("file/houses.db")), defaultHouses());
    QVERIFY(!repository.open());
    QVERIFY(!repository.lastError().isEmpty());
    QVERIFY(repository.houses().empty());
    QVERIFY(!repository.setInGrid(QStringLiteral("1"), true));
}

// Round trip of both optional prices; reset clears them.
void TestPersistence::repositoryPrices()
{
    {
        std::unique_ptr<HouseRepository> repository = openRepository();
        QVERIFY(repository);
        for (const House &house : repository->houses()) {
            QVERIFY(!house.providerPrice.has_value());
            QVERIFY(!house.feedInTariff.has_value());
        }
        House house = repository->houses().front();
        house.providerPrice = 0.37;
        house.feedInTariff = 0.09;
        QVERIFY(repository->updateHouse(house));
        House negative = house;
        negative.feedInTariff = -0.1;
        QVERIFY(!repository->updateHouse(negative));
    }
    std::unique_ptr<HouseRepository> reopened = openRepository();
    QVERIFY(reopened);
    House stored = reopened->houses().front();
    QCOMPARE(stored.providerPrice, std::optional<double>(0.37));
    QCOMPARE(stored.feedInTariff, std::optional<double>(0.09));
    stored.feedInTariff.reset();
    QVERIFY(reopened->updateHouse(stored));
    QVERIFY(!reopened->houses().front().feedInTariff.has_value());
    QCOMPARE(reopened->houses().front().providerPrice, std::optional<double>(0.37));
    QVERIFY(reopened->resetToDefaults());
    QVERIFY(!reopened->houses().front().providerPrice.has_value());
}

// Creates a database with the schema of the Python backend, then opens it.
void TestPersistence::repositoryMigratesOldSchema()
{
    const QString path = m_dir->filePath(QStringLiteral("sub/houses.db"));
    QVERIFY(QDir().mkpath(m_dir->filePath(QStringLiteral("sub"))));
    {
        QSqlDatabase database = QSqlDatabase::addDatabase(QStringLiteral("QSQLITE"), QStringLiteral("old-schema"));
        database.setDatabaseName(path);
        QVERIFY(database.open());
        QSqlQuery query(database);
        QVERIFY(query.exec(QStringLiteral("CREATE TABLE houses (id TEXT PRIMARY KEY, solar_p BOOLEAN DEFAULT 0, "
                                          "people INTEGER, heat_pump BOOLEAN DEFAULT 0, ev INTEGER, "
                                          "in_grid BOOLEAN DEFAULT 0)")));
        QVERIFY(query.exec(QStringLiteral("INSERT INTO houses VALUES ('1', 1, 2, 0, 0, 1)")));
        query.finish();
        database.close();
    }
    QSqlDatabase::removeDatabase(QStringLiteral("old-schema"));

    std::unique_ptr<HouseRepository> repository = openRepository();
    QVERIFY(repository);
    const HouseList houses = repository->houses();
    QCOMPARE(houses.size(), std::size_t(23));
    QCOMPARE(houses.front().persons, 2);
    QVERIFY(houses.front().partOfGrid);
    QVERIFY(!houses.front().providerPrice.has_value());
    // Rows of old databases get the default solar system.
    QCOMPARE(houses.front().roofTilt, 30.0);
    QCOMPARE(houses.front().orientation, Orientation::South);
    QVERIFY(!houses.front().peakPower.has_value());
    House house = houses.front();
    house.providerPrice = 0.31;
    QVERIFY(repository->updateHouse(house));
    QCOMPARE(repository->houses().front().providerPrice, std::optional<double>(0.31));
}

// The 1.1.0 schema had "sell_price"; it is ignored, "feed_in_tariff" is added.
void TestPersistence::repositoryMigratesVersion110()
{
    const QString path = m_dir->filePath(QStringLiteral("sub/houses.db"));
    QVERIFY(QDir().mkpath(m_dir->filePath(QStringLiteral("sub"))));
    {
        QSqlDatabase database = QSqlDatabase::addDatabase(QStringLiteral("QSQLITE"), QStringLiteral("v110-schema"));
        database.setDatabaseName(path);
        QVERIFY(database.open());
        QSqlQuery query(database);
        QVERIFY(query.exec(QStringLiteral("CREATE TABLE houses (id TEXT PRIMARY KEY, solar_p BOOLEAN DEFAULT 0, "
                                          "people INTEGER, heat_pump BOOLEAN DEFAULT 0, ev INTEGER, "
                                          "in_grid BOOLEAN DEFAULT 0, provider_price REAL DEFAULT NULL, "
                                          "sell_price REAL DEFAULT NULL)")));
        QVERIFY(query.exec(QStringLiteral("INSERT INTO houses VALUES ('1', 1, 6, 0, 0, 1, 0.38, 0.2)")));
        query.finish();
        database.close();
    }
    QSqlDatabase::removeDatabase(QStringLiteral("v110-schema"));

    std::unique_ptr<HouseRepository> repository = openRepository();
    QVERIFY(repository);
    const House house = repository->houses().front();
    QCOMPARE(house.providerPrice, std::optional<double>(0.38));
    QVERIFY(!house.feedInTariff.has_value());
    House changed = house;
    changed.feedInTariff = 0.0812;
    QVERIFY(repository->updateHouse(changed));
    QCOMPARE(repository->houses().front().feedInTariff, std::optional<double>(0.0812));
}

// Round trip of the solar system values; invalid tilts are rejected.
void TestPersistence::repositorySolarSystem()
{
    {
        std::unique_ptr<HouseRepository> repository = openRepository();
        QVERIFY(repository);
        House house = repository->houses().front();
        QCOMPARE(house.roofTilt, 30.0);
        QCOMPARE(house.orientation, Orientation::South);
        QVERIFY(!house.peakPower.has_value());
        house.peakPower = 7.5;
        house.roofTilt = 42.0;
        house.orientation = Orientation::NorthWest;
        QVERIFY(repository->updateHouse(house));
        House invalid = house;
        invalid.roofTilt = 95.0;
        QVERIFY(!repository->updateHouse(invalid));
        invalid.roofTilt = 20.0;
        invalid.peakPower = -1.0;
        QVERIFY(!repository->updateHouse(invalid));
    }
    std::unique_ptr<HouseRepository> reopened = openRepository();
    QVERIFY(reopened);
    const House stored = reopened->houses().front();
    QCOMPARE(stored.peakPower, std::optional<double>(7.5));
    QCOMPARE(stored.roofTilt, 42.0);
    QCOMPARE(stored.orientation, Orientation::NorthWest);
    QVERIFY(reopened->resetToDefaults());
    const House reset = reopened->houses().front();
    QVERIFY(!reset.peakPower.has_value());
    QCOMPARE(reset.roofTilt, 30.0);
    QCOMPARE(reset.orientation, Orientation::South);
}

// Zoom, animations, geometry and the last settings file.
void TestPersistence::settingsViewValues()
{
    AppSettings settings(std::make_unique<JsonFileSettingsStorage>(m_dir->filePath(QStringLiteral("v.json"))));
    QCOMPARE(settings.zoomFactor(), 1.0);
    QVERIFY(!settings.seasonAnimations());
    QVERIFY(!settings.energyAnimations());
    QVERIFY(settings.lastSettingsFile().isEmpty());
    settings.setZoomFactor(1.3);
    settings.setSeasonAnimations(true);
    settings.setEnergyAnimations(true);
    settings.setWindowGeometry(QByteArray("geometry"));
    settings.setLastSettingsFile(QStringLiteral("/tmp/scenario.json"));
    QVERIFY(settings.sync());
    AppSettings reloaded(std::make_unique<JsonFileSettingsStorage>(m_dir->filePath(QStringLiteral("v.json"))));
    QCOMPARE(reloaded.zoomFactor(), 1.3);
    QVERIFY(reloaded.seasonAnimations());
    QVERIFY(reloaded.energyAnimations());
    QCOMPARE(reloaded.windowGeometry(), QByteArray("geometry"));
    QCOMPARE(reloaded.lastSettingsFile(), QStringLiteral("/tmp/scenario.json"));
    QVERIFY(reloaded.fileName().endsWith(QStringLiteral("v.json")));
}

// Groups, value types, Base64 geometry and the layout version in the file.
void TestPersistence::settingsJsonLayout()
{
    const QString file = m_dir->filePath(QStringLiteral("layout.json"));
    {
        AppSettings settings(std::make_unique<JsonFileSettingsStorage>(file));
        QVERIFY(!QFileInfo::exists(file)); // nothing changed, nothing written
        settings.setZoomFactor(1.5);
        settings.setWindowGeometry(QByteArray("\x01\x02geometry"));
        QVERIFY(settings.sync());
    }
    QFile json(file);
    QVERIFY(json.open(QIODevice::ReadOnly));
    QJsonParseError error;
    const QJsonDocument document = QJsonDocument::fromJson(json.readAll(), &error);
    QCOMPARE(error.error, QJsonParseError::NoError);
    const QJsonObject root = document.object();
    QCOMPARE(root.value(QStringLiteral("formatVersion")).toInt(), AppSettings::FormatVersion);
    QCOMPARE(root.value(QStringLiteral("application")).toString(), QStringLiteral("NEnergy"));
    QCOMPARE(root.value(QStringLiteral("view")).toObject().value(QStringLiteral("zoom")).toDouble(), 1.5);
    QCOMPARE(QByteArray::fromBase64(
                 root.value(QStringLiteral("window")).toObject().value(QStringLiteral("geometry")).toString().toLatin1()),
             QByteArray("\x01\x02geometry"));
    QVERIFY(!root.contains(QStringLiteral("calculation")));
}

// A preference file of version 1.2.0 still contained the calculation group.
void TestPersistence::settingsDropsOutdatedGroups()
{
    const QByteArray old = QByteArrayLiteral(
        "{\"application\":\"NEnergy\",\"formatVersion\":1,\"calculation\":{\"fee\":0.2},"
        "\"general\":{\"showIntroduction\":false},\"view\":{\"zoom\":1.2}}");
    std::unique_ptr<MemorySettingsStorage> storage = std::make_unique<MemorySettingsStorage>(old);
    AppSettings settings(std::move(storage));
    QCOMPARE(settings.zoomFactor(), 1.2);
    QVERIFY(settings.sync());
    const QJsonObject root = settings.toJson();
    QVERIFY(!root.contains(QStringLiteral("calculation")));
    QVERIFY(!root.contains(QStringLiteral("general")));
    QVERIFY(root.contains(QStringLiteral("view")));
}

// Broken files and wrong types fall back to the defaults.
void TestPersistence::settingsInvalidJson()
{
    const QString file = m_dir->filePath(QStringLiteral("broken.json"));
    {
        QFile broken(file);
        QVERIFY(broken.open(QIODevice::WriteOnly));
        broken.write("{ not json");
    }
    QTest::ignoreMessage(QtWarningMsg, QRegularExpression(QStringLiteral("invalid settings file")));
    AppSettings settings(std::make_unique<JsonFileSettingsStorage>(file));
    QCOMPARE(settings.zoomFactor(), 1.0);

    AppSettings typed(std::make_unique<MemorySettingsStorage>(
        QByteArrayLiteral("{\"view\":{\"zoom\":true,\"seasonAnimations\":1}}")));
    QCOMPARE(typed.zoomFactor(), 1.0);
    QVERIFY(!typed.seasonAnimations());
}

// In-memory storage: same behaviour without a file.
void TestPersistence::settingsMemoryStorage()
{
    std::unique_ptr<MemorySettingsStorage> storage = std::make_unique<MemorySettingsStorage>();
    QVERIFY(!storage->exists());
    AppSettings settings(std::move(storage));
    QCOMPARE(settings.fileName(), QStringLiteral(":memory:"));
    settings.setZoomFactor(0.8);
    QVERIFY(settings.sync());
    AppSettings copy(std::make_unique<MemorySettingsStorage>(settings.toJsonText()));
    QCOMPARE(copy.zoomFactor(), 0.8);
    QVERIFY(AppSettings::defaultFileName().endsWith(QStringLiteral("NEnergy/NEnergy.json")));
}

// Defaults, a changed document written to a file and read back.
void TestPersistence::documentRoundTrip()
{
    const HouseList defaults = defaultHouses();
    const SettingsDocument standard = SettingsDocument::defaults(defaults, 2026);
    QCOMPARE(standard.config, SimulationConfig::defaults());
    QCOMPARE(standard.houses.size(), defaults.size());
    QCOMPARE(standard.notifications, NotificationSettings{});
    QCOMPARE(standard.year, 2026);

    SettingsDocument document = standard;
    document.config.fee = 0.2;
    document.config.feedInTariff = 0.081;
    document.houses[0].partOfGrid = true;
    document.houses[0].peakPower = 7.5;
    document.houses[0].orientation = Orientation::SouthWest;
    document.houses[0].roofTilt = 35.0;
    document.houses[1].providerPrice = 0.33;
    document.houses[5].hasSolar = true;
    document.houses[5].evCount = 2;
    document.notifications.enabled = false;
    document.notifications.priceThresholdValue = 0.31;
    document.year = 2031;
    QVERIFY(document != standard);

    const QString file = m_dir->filePath(QStringLiteral("scenario.json"));
    JsonFileSettingsStorage storage(file);
    QVERIFY(storage.save(document.toJsonText()));
    QString error;
    const std::optional<SettingsDocument> loaded = SettingsDocument::fromJson(storage.load(), defaults, 2026, &error);
    QVERIFY2(loaded.has_value(), qPrintable(error));
    QCOMPARE(loaded->config, document.config);
    QCOMPARE(loaded->houses, document.houses);
    QCOMPARE(loaded->notifications, document.notifications);
    QCOMPARE(loaded->year, 2031);
    QVERIFY(*loaded == document);

    const QJsonObject root = document.toJson();
    QCOMPARE(root.value(QStringLiteral("application")).toString(), QStringLiteral("NEnergy"));
    QCOMPARE(root.value(QStringLiteral("type")).toString(), QStringLiteral("settings"));
    QCOMPARE(root.value(QStringLiteral("formatVersion")).toInt(), SettingsDocument::FormatVersion);
    QCOMPARE(root.value(QStringLiteral("version")).toString(), QStringLiteral(NENERGY_VERSION));
    QCOMPARE(root.value(QStringLiteral("calculation")).toObject().size(),
             static_cast<qsizetype>(SimulationConfig::fields().size()));
    QCOMPARE(root.value(QStringLiteral("houses")).toArray().size(), static_cast<qsizetype>(defaults.size()));
    QCOMPARE(root.value(QStringLiteral("simulation")).toObject().value(QStringLiteral("year")).toInt(), 2031);
}

// Foreign files are rejected; missing or invalid values keep the defaults.
void TestPersistence::documentValidation()
{
    const HouseList defaults = defaultHouses();
    QString error;
    QVERIFY(!SettingsDocument::fromJson("{ broken", defaults, 2026, &error).has_value());
    QVERIFY(!error.isEmpty());
    error.clear();
    QVERIFY(!SettingsDocument::fromJson("[1, 2]", defaults, 2026, &error).has_value());
    QVERIFY(!error.isEmpty());
    QVERIFY(!SettingsDocument::fromJson("{\"application\":\"Other\",\"type\":\"settings\"}", defaults, 2026)
                 .has_value());
    QVERIFY(!SettingsDocument::fromJson("{\"application\":\"NEnergy\",\"formatVersion\":1}", defaults, 2026)
                 .has_value());
    QVERIFY(!SettingsDocument::fromJson("{\"application\":\"NEnergy\",\"type\":\"settings\",\"formatVersion\":99}",
                                        defaults, 2026)
                 .has_value());

    // A minimal file gives the defaults.
    const std::optional<SettingsDocument> minimal =
        SettingsDocument::fromJson("{\"application\":\"NEnergy\",\"type\":\"settings\"}", defaults, 2027);
    QVERIFY(minimal.has_value());
    QVERIFY(*minimal == SettingsDocument::defaults(defaults, 2027));

    // Out of range, wrong types and unknown houses are ignored.
    const std::optional<SettingsDocument> partial = SettingsDocument::fromJson(
        "{\"application\":\"NEnergy\",\"type\":\"settings\","
        "\"calculation\":{\"fee\":\"0.2\",\"performance_ratio\":-5,\"feed_in_tariff\":0.09},"
        "\"houses\":[{\"id\":\"unknown\",\"solar_p\":1},{\"id\":\"9\",\"part_of_grid\":true,\"roof_tilt\":120}],"
        "\"notifications\":{\"enabled\":\"no\",\"netFlowFlip\":true},"
        "\"simulation\":{\"year\":12}}",
        defaults, 2026);
    QVERIFY(partial.has_value());
    QCOMPARE(partial->config.fee, SimulationConfig::defaults().fee);
    QCOMPARE(partial->config.performanceRatio, SimulationConfig::defaults().performanceRatio);
    QCOMPARE(partial->config.feedInTariff, 0.09);
    QCOMPARE(partial->houses.size(), defaults.size());
    const House &nine = partial->houses[static_cast<std::size_t>(indexOfHouse(partial->houses, QStringLiteral("9")))];
    QVERIFY(nine.partOfGrid);
    QCOMPARE(nine.roofTilt, 30.0);
    QVERIFY(partial->notifications.enabled);
    QVERIFY(partial->notifications.netFlowFlip);
    QCOMPARE(partial->year, 2026);
}

// houseToJson and updateHouseFromJson are inverse to each other.
void TestPersistence::houseJson()
{
    House house;
    house.id = QStringLiteral("7");
    house.hasSolar = true;
    house.persons = 4;
    house.hasHeatPump = true;
    house.evCount = 1;
    house.partOfGrid = true;
    house.feedInTariff = 0.08;
    house.peakPower = 9.9;
    house.roofTilt = 25.0;
    house.orientation = Orientation::East;
    const QJsonObject object = houseToJson(house);
    QCOMPARE(object.value(QStringLiteral("solar_p")).toInt(), 1);
    QVERIFY(object.value(QStringLiteral("provider_price")).isNull());
    QCOMPARE(object.value(QStringLiteral("orientation")).toString(), QStringLiteral("E"));
    House copy;
    copy.id = house.id;
    copy.providerPrice = 0.5; // null resets it
    updateHouseFromJson(copy, object);
    QCOMPARE(copy, house);

    QJsonObject invalid;
    invalid.insert(QStringLiteral("people"), -3);
    invalid.insert(QStringLiteral("peak_power"), -1.0);
    invalid.insert(QStringLiteral("orientation"), QStringLiteral("Up"));
    invalid.insert(QStringLiteral("heat_pump"), QStringLiteral("yes"));
    updateHouseFromJson(copy, invalid);
    QCOMPARE(copy, house);
}

// The model takes over equipment and grid flags in one step.
void TestPersistence::modelLoadSettings()
{
    WeatherData weather;
    QVERIFY(weather.loadFromResource());
    EnergyModel model(openRepository(), weather, SimulationConfig{});
    QSignalSpy spy(&model, &EnergyModel::resultChanged);
    HouseList houses = model.defaultHouses();
    houses[0].partOfGrid = true; // house 1, solar
    houses[0].roofTilt = 45.0;
    houses[4].partOfGrid = true; // house 9, buyer
    SimulationConfig config;
    config.fee = 0.15;
    QVERIFY(model.loadSettings(config, houses));
    QCOMPARE(spy.count(), 1);
    QCOMPARE(model.config().fee, 0.15);
    QVERIFY(model.houses()[0].partOfGrid);
    QCOMPARE(model.houses()[0].roofTilt, 45.0);
    QVERIFY(model.houses()[4].partOfGrid);
    QVERIFY(!model.houses()[1].partOfGrid);
    QVERIFY(model.result()->validGrid());
}

// Clicking houses changes grid validity and prices.
void TestPersistence::modelToggleRecomputes()
{
    WeatherData weather;
    QVERIFY(weather.loadFromResource());
    EnergyModel model(openRepository(), weather, SimulationConfig{});
    QSignalSpy spy(&model, &EnergyModel::resultChanged);
    QVERIFY(!model.result()->validGrid());
    QCOMPARE(model.result()->panel(100).currentGridPriceBuyer, -1.0);

    QVERIFY(model.toggleHouse(QStringLiteral("1")));  // seller
    QVERIFY(model.toggleHouse(QStringLiteral("9")));  // buyer
    QCOMPARE(spy.count(), 2);
    QVERIFY(model.result()->validGrid());
    QVERIFY(model.result()->panel(100).currentGridPriceBuyer > 0.0);

    QVERIFY(!model.toggleHouse(QStringLiteral("nope")));
    QVERIFY(model.setAllInGrid(false));
    QVERIFY(!model.result()->validGrid());
}

// New parameters and equipment are used for the next result.
void TestPersistence::modelApplySettings()
{
    WeatherData weather;
    QVERIFY(weather.loadFromResource());
    EnergyModel model(openRepository(), weather, SimulationConfig{});
    QVERIFY(model.setAllInGrid(true));
    const double before = model.result()->panel(180).totalGeneration;

    SimulationConfig config = model.config();
    config.installedPowerKwp = 20.0;
    HouseList houses = model.houses();
    houses[static_cast<std::size_t>(indexOfHouse(houses, QStringLiteral("9")))].hasSolar = true;
    QVERIFY(model.applySettings(config, houses));
    QCOMPARE(model.config().installedPowerKwp, 20.0);
    QVERIFY(model.houses()[static_cast<std::size_t>(indexOfHouse(model.houses(), QStringLiteral("9")))].hasSolar);
    QVERIFY(model.result()->panel(180).totalGeneration > before * 1.9);
}

// defaultHouses() merges defaults and current grid flags.
void TestPersistence::modelDefaultHousesKeepGridFlags()
{
    WeatherData weather;
    QVERIFY(weather.loadFromResource());
    EnergyModel model(openRepository(), weather, SimulationConfig{});
    QVERIFY(model.setHouseInGrid(QStringLiteral("15"), true));
    HouseList changed = model.houses();
    changed[6].persons = 1;
    QVERIFY(model.applySettings(model.config(), changed));
    const HouseList defaults = model.defaultHouses();
    QCOMPARE(defaults[6].id, QStringLiteral("15"));
    QCOMPARE(defaults[6].persons, 12);
    QVERIFY(defaults[6].partOfGrid);
    QVERIFY(!defaults[0].partOfGrid);
}

QTEST_GUILESS_MAIN(TestPersistence)
#include "tst_persistence.moc"
