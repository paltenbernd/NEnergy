// SPDX-FileCopyrightText: 2026 Peter Altenbernd <peter.altenbernd@h-da.de>
// SPDX-License-Identifier: GPL-3.0-or-later

#include "HouseRepository.h"

#include <QDir>
#include <QFileInfo>
#include <QSqlDatabase>
#include <QSqlError>
#include <QSqlQuery>
#include <QStandardPaths>
#include <QUuid>
#include <QVariant>

namespace NEnergy {

// Stores the configuration; the connection is created in open().
HouseRepository::HouseRepository(QString databasePath, HouseList defaults)
    : m_databasePath(std::move(databasePath))
    , m_defaults(std::move(defaults))
    , m_connectionName(QStringLiteral("nenergy-houses-") + QUuid::createUuid().toString(QUuid::WithoutBraces))
{
}

// Closes the connection before removing it from the connection registry.
HouseRepository::~HouseRepository()
{
    {
        QSqlDatabase database = QSqlDatabase::database(m_connectionName, false);
        if (database.isValid()) {
            database.close();
        }
    }
    QSqlDatabase::removeDatabase(m_connectionName);
}

// Creates the directory, the table and the default rows when needed.
bool HouseRepository::open()
{
    const QFileInfo info(m_databasePath);
    const bool inMemory = m_databasePath == QStringLiteral(":memory:");
    if (!inMemory && !QDir().mkpath(info.absolutePath())) {
        m_lastError = QStringLiteral("cannot create directory %1").arg(info.absolutePath());
        return false;
    }
    QSqlDatabase database = QSqlDatabase::addDatabase(QStringLiteral("QSQLITE"), m_connectionName);
    database.setDatabaseName(m_databasePath);
    if (!database.open()) {
        m_lastError = database.lastError().text();
        return false;
    }
    const bool created = exec(QStringLiteral(
        "CREATE TABLE IF NOT EXISTS houses ("
        " id TEXT PRIMARY KEY,"
        " solar_p BOOLEAN DEFAULT 0,"
        " people INTEGER,"
        " heat_pump BOOLEAN DEFAULT 0,"
        " ev INTEGER,"
        " in_grid BOOLEAN DEFAULT 0,"
        " provider_price REAL DEFAULT NULL,"
        " feed_in_tariff REAL DEFAULT NULL,"
        " peak_power REAL DEFAULT NULL,"
        " roof_tilt REAL DEFAULT 30,"
        " orientation TEXT DEFAULT 'S')"));
    if (!created || !migrate()) {
        return false;
    }
    database.transaction();
    QSqlQuery insert(database);
    insert.prepare(QStringLiteral(
        "INSERT OR IGNORE INTO houses (id, solar_p, people, heat_pump, ev, provider_price, feed_in_tariff,"
        " peak_power, roof_tilt, orientation) VALUES (?, ?, ?, ?, ?, ?, ?, ?, ?, ?)"));
    for (const House &house : m_defaults) {
        insert.addBindValue(house.id);
        insert.addBindValue(house.hasSolar ? 1 : 0);
        insert.addBindValue(house.persons);
        insert.addBindValue(house.hasHeatPump ? 1 : 0);
        insert.addBindValue(house.evCount);
        insert.addBindValue(priceToVariant(house.providerPrice));
        insert.addBindValue(priceToVariant(house.feedInTariff));
        insert.addBindValue(priceToVariant(house.peakPower));
        insert.addBindValue(house.roofTilt);
        insert.addBindValue(SolarOrientation::code(house.orientation));
        if (!insert.exec()) {
            m_lastError = insert.lastError().text();
            database.rollback();
            return false;
        }
    }
    database.commit();
    m_open = true;
    return true;
}

// Returns whether open() succeeded.
bool HouseRepository::isOpen() const
{
    return m_open;
}

// Reads all rows ordered by insertion (rowid) like the backend's SELECT.
HouseList HouseRepository::houses() const
{
    HouseList result;
    if (!m_open) {
        return result;
    }
    QSqlQuery query(QSqlDatabase::database(m_connectionName));
    if (!query.exec(QStringLiteral(
            "SELECT id, solar_p, people, heat_pump, ev, in_grid, provider_price, feed_in_tariff,"
            " peak_power, roof_tilt, orientation FROM houses ORDER BY rowid"))) {
        return result;
    }
    while (query.next()) {
        House house;
        house.id = query.value(0).toString();
        house.hasSolar = query.value(1).toInt() != 0;
        house.persons = query.value(2).toInt();
        house.hasHeatPump = query.value(3).toInt() != 0;
        house.evCount = query.value(4).toInt();
        house.partOfGrid = query.value(5).toInt() != 0;
        house.providerPrice = priceFromVariant(query.value(6));
        house.feedInTariff = priceFromVariant(query.value(7));
        house.peakPower = priceFromVariant(query.value(8));
        house.roofTilt = query.value(9).isNull() ? SolarOrientation::DefaultTilt : query.value(9).toDouble();
        house.orientation =
            SolarOrientation::fromCode(query.value(10).toString()).value_or(SolarOrientation::DefaultOrientation);
        result.push_back(house);
    }
    return result;
}

// UPDATE houses SET in_grid = ? WHERE id = ?; fails for unknown ids.
bool HouseRepository::setInGrid(const QString &houseId, bool inGrid)
{
    if (!m_open) {
        return false;
    }
    QSqlQuery query(QSqlDatabase::database(m_connectionName));
    query.prepare(QStringLiteral("UPDATE houses SET in_grid = ? WHERE id = ?"));
    query.addBindValue(inGrid ? 1 : 0);
    query.addBindValue(houseId);
    if (!query.exec()) {
        m_lastError = query.lastError().text();
        return false;
    }
    return query.numRowsAffected() > 0;
}

// UPDATE houses SET in_grid = ? for every row.
bool HouseRepository::setAllInGrid(bool inGrid)
{
    if (!m_open) {
        return false;
    }
    QSqlQuery query(QSqlDatabase::database(m_connectionName));
    query.prepare(QStringLiteral("UPDATE houses SET in_grid = ?"));
    query.addBindValue(inGrid ? 1 : 0);
    if (!query.exec()) {
        m_lastError = query.lastError().text();
        return false;
    }
    return true;
}

// Writes the equipment columns of one house; validates the counts.
bool HouseRepository::updateHouse(const House &house)
{
    if (!m_open || house.persons < 0 || house.evCount < 0 || house.providerPrice.value_or(0.0) < 0.0
        || house.feedInTariff.value_or(0.0) < 0.0 || house.peakPower.value_or(0.0) < 0.0
        || house.roofTilt < SolarOrientation::MinimumTilt || house.roofTilt > SolarOrientation::MaximumTilt) {
        return false;
    }
    QSqlQuery query(QSqlDatabase::database(m_connectionName));
    query.prepare(QStringLiteral("UPDATE houses SET solar_p = ?, people = ?, heat_pump = ?, ev = ?,"
                                 " provider_price = ?, feed_in_tariff = ?, peak_power = ?, roof_tilt = ?,"
                                 " orientation = ? WHERE id = ?"));
    query.addBindValue(house.hasSolar ? 1 : 0);
    query.addBindValue(house.persons);
    query.addBindValue(house.hasHeatPump ? 1 : 0);
    query.addBindValue(house.evCount);
    query.addBindValue(priceToVariant(house.providerPrice));
    query.addBindValue(priceToVariant(house.feedInTariff));
    query.addBindValue(priceToVariant(house.peakPower));
    query.addBindValue(house.roofTilt);
    query.addBindValue(SolarOrientation::code(house.orientation));
    query.addBindValue(house.id);
    if (!query.exec()) {
        m_lastError = query.lastError().text();
        return false;
    }
    return query.numRowsAffected() > 0;
}

// Updates all houses atomically; rolls back if one update fails.
bool HouseRepository::updateHouses(const HouseList &houses)
{
    if (!m_open) {
        return false;
    }
    QSqlDatabase database = QSqlDatabase::database(m_connectionName);
    database.transaction();
    for (const House &house : houses) {
        if (!updateHouse(house)) {
            database.rollback();
            return false;
        }
    }
    return database.commit();
}

// Writes the default equipment back into every row.
bool HouseRepository::resetToDefaults()
{
    return updateHouses(m_defaults);
}

// Returns the default houses.
const HouseList &HouseRepository::defaults() const
{
    return m_defaults;
}

// Returns the last error text.
QString HouseRepository::lastError() const
{
    return m_lastError;
}

// Returns the database file path.
QString HouseRepository::databasePath() const
{
    return m_databasePath;
}

// ~/.local/share/<organization>/<application>/houses.db
QString HouseRepository::defaultDatabasePath()
{
    return QStandardPaths::writableLocation(QStandardPaths::AppDataLocation) + QStringLiteral("/houses.db");
}

// Adds the price columns to databases created by older versions (or by the
// original backend), which only know the equipment columns. The column
// "sell_price" of version 1.1.0 (selling price to the neighbourhood per
// house) is no longer used, because that price is global now.
bool HouseRepository::migrate()
{
    QSqlQuery info(QSqlDatabase::database(m_connectionName));
    if (!info.exec(QStringLiteral("PRAGMA table_info(houses)"))) {
        m_lastError = info.lastError().text();
        return false;
    }
    bool hasProviderPrice = false;
    bool hasFeedInTariff = false;
    bool hasPeakPower = false;
    bool hasRoofTilt = false;
    bool hasOrientation = false;
    while (info.next()) {
        const QString column = info.value(1).toString();
        hasProviderPrice = hasProviderPrice || column == QStringLiteral("provider_price");
        hasFeedInTariff = hasFeedInTariff || column == QStringLiteral("feed_in_tariff");
        hasPeakPower = hasPeakPower || column == QStringLiteral("peak_power");
        hasRoofTilt = hasRoofTilt || column == QStringLiteral("roof_tilt");
        hasOrientation = hasOrientation || column == QStringLiteral("orientation");
    }
    info.finish();
    if (!hasProviderPrice
        && !exec(QStringLiteral("ALTER TABLE houses ADD COLUMN provider_price REAL DEFAULT NULL"))) {
        return false;
    }
    if (!hasFeedInTariff
        && !exec(QStringLiteral("ALTER TABLE houses ADD COLUMN feed_in_tariff REAL DEFAULT NULL"))) {
        return false;
    }
    // Solar system per house (version 1.2.0); existing rows get the defaults.
    if (!hasPeakPower && !exec(QStringLiteral("ALTER TABLE houses ADD COLUMN peak_power REAL DEFAULT NULL"))) {
        return false;
    }
    if (!hasRoofTilt && !exec(QStringLiteral("ALTER TABLE houses ADD COLUMN roof_tilt REAL DEFAULT 30"))) {
        return false;
    }
    if (!hasOrientation && !exec(QStringLiteral("ALTER TABLE houses ADD COLUMN orientation TEXT DEFAULT 'S'"))) {
        return false;
    }
    return true;
}

// An empty price is stored as SQL NULL.
QVariant HouseRepository::priceToVariant(const std::optional<double> &price)
{
    return price.has_value() ? QVariant(*price) : QVariant(QMetaType::fromType<double>());
}

// SQL NULL becomes an empty price.
std::optional<double> HouseRepository::priceFromVariant(const QVariant &value)
{
    if (value.isNull()) {
        return std::nullopt;
    }
    return value.toDouble();
}

// Runs a plain SQL statement on this repository's connection.
bool HouseRepository::exec(const QString &statement)
{
    QSqlQuery query(QSqlDatabase::database(m_connectionName));
    if (!query.exec(statement)) {
        m_lastError = query.lastError().text();
        return false;
    }
    return true;
}

} // namespace NEnergy
