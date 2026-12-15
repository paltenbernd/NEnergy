// SPDX-FileCopyrightText: 2026 Peter Altenbernd <peter.altenbernd@h-da.de>
// SPDX-License-Identifier: GPL-3.0-or-later

#pragma once

#include "HouseRepository.h"
#include "SimulationConfig.h"
#include "SimulationResult.h"
#include "WeatherData.h"

#include <QObject>
#include <QString>

#include <memory>

namespace NEnergy {

// Application model replacing the FastAPI backend: it owns the house
// repository, the weather data and the calculation parameters and keeps an
// up-to-date SimulationResult.
class EnergyModel : public QObject
{
    Q_OBJECT

public:
    // Takes ownership of an already opened repository.
    EnergyModel(std::unique_ptr<HouseRepository> repository, WeatherData weather, SimulationConfig config);

    // Returns the current houses.
    const HouseList &houses() const;

    // Returns the current calculation parameters.
    const SimulationConfig &config() const;

    // Returns the weather data set.
    const WeatherData &weather() const;

    // Returns the result for the current houses and parameters.
    std::shared_ptr<const SimulationResult> result() const;

    // Returns the default equipment of the houses (grid flags of the
    // current houses are preserved).
    HouseList defaultHouses() const;

    // Returns the last error message.
    QString errorString() const;

public Q_SLOTS:
    // Adds a house to the grid or removes it (click on a house).
    bool toggleHouse(const QString &houseId);

    // Adds a house to the grid or removes it.
    bool setHouseInGrid(const QString &houseId, bool inGrid);

    // Adds all houses to the grid or removes all of them.
    bool setAllInGrid(bool inGrid);

    // Stores new parameters and house equipment and recomputes the year.
    bool applySettings(const NEnergy::SimulationConfig &config, const NEnergy::HouseList &houses);

    // Replaces parameters, equipment and grid membership of all houses (a
    // loaded settings file), then recomputes once.
    bool loadSettings(const NEnergy::SimulationConfig &config, const NEnergy::HouseList &houses);

Q_SIGNALS:
    // Emitted after the simulation result was recomputed.
    void resultChanged();

    // Emitted when a database operation failed.
    void errorOccurred(const QString &message);

private:
    // Reloads the houses from the database and recomputes the result.
    void reload();

    // Reports a failed database operation.
    void reportError(const QString &operation);

    std::unique_ptr<HouseRepository> m_repository;
    WeatherData m_weather;
    SimulationConfig m_config;
    HouseList m_houses;
    std::shared_ptr<const SimulationResult> m_result;
    QString m_error;
};

} // namespace NEnergy
