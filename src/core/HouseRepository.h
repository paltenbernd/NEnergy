// SPDX-FileCopyrightText: 2026 Peter Altenbernd <peter.altenbernd@h-da.de>
// SPDX-License-Identifier: GPL-3.0-or-later

#pragma once

#include "House.h"

#include <QString>
#include <QVariant>

#include <optional>

namespace NEnergy {

// Persists the households in an SQLite database with the same schema as the
// original backend (table "houses"). Every instance uses its own named
// QSqlDatabase connection, so several repositories can coexist (tests).
class HouseRepository
{
public:
    // Creates a repository that stores its data in the given database file
    // (":memory:" for a temporary in-memory database) and uses defaults as
    // initial content of a new database.
    HouseRepository(QString databasePath, HouseList defaults);

    // Closes and removes the database connection.
    ~HouseRepository();

    // Not copyable: the object owns a unique resource.
    HouseRepository(const HouseRepository &) = delete;

    // Not copy-assignable: the object owns a unique resource.
    HouseRepository &operator=(const HouseRepository &) = delete;

    // Opens (and if necessary creates and fills) the database.
    bool open();

    // Returns true after a successful open().
    bool isOpen() const;

    // Returns all houses in insertion order.
    HouseList houses() const;

    // Changes the grid participation of one house.
    bool setInGrid(const QString &houseId, bool inGrid);

    // Changes the grid participation of all houses.
    bool setAllInGrid(bool inGrid);

    // Stores solar panel, persons, heat pump, EV count, the individual prices
    // and the solar system (peak power, roof tilt 0..90°, orientation) of one
    // house; empty optional values are stored as NULL = default.
    bool updateHouse(const House &house);

    // Stores the equipment of several houses in one transaction.
    bool updateHouses(const HouseList &houses);

    // Restores the default equipment of all houses (grid flags are kept,
    // like the backend's /houses/reset-defaults).
    bool resetToDefaults();

    // Returns the default house list given to the constructor.
    const HouseList &defaults() const;

    // Returns the last database error.
    QString lastError() const;

    // Returns the path of the database file.
    QString databasePath() const;

    // Returns the default database location (~/.local/share/NEnergy/...).
    static QString defaultDatabasePath();

private:
    // Adds columns that are missing in databases of older versions.
    bool migrate();

    // Converts an optional price into a value for SQL (NULL if empty).
    static QVariant priceToVariant(const std::optional<double> &price);

    // Converts an SQL value into an optional price (empty for NULL).
    static std::optional<double> priceFromVariant(const QVariant &value);

    // Executes a statement without parameters.
    bool exec(const QString &statement);

    QString m_databasePath;
    HouseList m_defaults;
    QString m_connectionName;
    QString m_lastError;
    bool m_open = false;
};

} // namespace NEnergy
