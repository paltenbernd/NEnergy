// SPDX-FileCopyrightText: 2026 Peter Altenbernd <peter.altenbernd@h-da.de>
// SPDX-License-Identifier: GPL-3.0-or-later

#include "EnergyModel.h"

namespace NEnergy {

// Keeps the dependencies and computes the initial result.
EnergyModel::EnergyModel(std::unique_ptr<HouseRepository> repository, WeatherData weather, SimulationConfig config)
    : m_repository(std::move(repository))
    , m_weather(std::move(weather))
    , m_config(config)
{
    reload();
}

// Returns the houses of the last reload.
const HouseList &EnergyModel::houses() const
{
    return m_houses;
}

// Returns the parameters.
const SimulationConfig &EnergyModel::config() const
{
    return m_config;
}

// Returns the weather data.
const WeatherData &EnergyModel::weather() const
{
    return m_weather;
}

// Returns the shared, immutable result.
std::shared_ptr<const SimulationResult> EnergyModel::result() const
{
    return m_result;
}

// Default equipment combined with the current grid participation.
HouseList EnergyModel::defaultHouses() const
{
    HouseList defaults = m_repository ? m_repository->defaults() : HouseList{};
    for (House &house : defaults) {
        const int index = indexOfHouse(m_houses, house.id);
        if (index >= 0) {
            house.partOfGrid = m_houses[static_cast<std::size_t>(index)].partOfGrid;
        }
    }
    return defaults;
}

// Returns the last error message.
QString EnergyModel::errorString() const
{
    return m_error;
}

// Inverts the grid participation of a house.
bool EnergyModel::toggleHouse(const QString &houseId)
{
    const int index = indexOfHouse(m_houses, houseId);
    if (index < 0) {
        return false;
    }
    return setHouseInGrid(houseId, !m_houses[static_cast<std::size_t>(index)].partOfGrid);
}

// Writes the grid flag of one house and recomputes.
bool EnergyModel::setHouseInGrid(const QString &houseId, bool inGrid)
{
    if (!m_repository || !m_repository->setInGrid(houseId, inGrid)) {
        reportError(QStringLiteral("update-grid"));
        return false;
    }
    reload();
    return true;
}

// Writes the grid flag of all houses and recomputes.
bool EnergyModel::setAllInGrid(bool inGrid)
{
    if (!m_repository || !m_repository->setAllInGrid(inGrid)) {
        reportError(QStringLiteral("update-grid"));
        return false;
    }
    reload();
    return true;
}

// Stores parameters and equipment, then recomputes.
bool EnergyModel::applySettings(const SimulationConfig &config, const HouseList &houses)
{
    m_config = config;
    bool ok = true;
    if (m_repository && !houses.empty()) {
        ok = m_repository->updateHouses(houses);
        if (!ok) {
            reportError(QStringLiteral("houses/update"));
        }
    }
    reload();
    return ok;
}

// Equipment first, then the grid flag of every house; one recomputation.
bool EnergyModel::loadSettings(const SimulationConfig &config, const HouseList &houses)
{
    m_config = config;
    bool ok = true;
    if (m_repository) {
        ok = m_repository->updateHouses(houses);
        for (const House &house : houses) {
            ok = m_repository->setInGrid(house.id, house.partOfGrid) && ok;
        }
        if (!ok) {
            reportError(QStringLiteral("houses/load"));
        }
    }
    reload();
    return ok;
}

// Reads the houses and replaces the result.
void EnergyModel::reload()
{
    if (m_repository) {
        m_houses = m_repository->houses();
    }
    m_result = SimulationResult::compute(m_houses, m_weather, m_config);
    Q_EMIT resultChanged();
}

// Stores and emits an error message.
void EnergyModel::reportError(const QString &operation)
{
    m_error = operation + QStringLiteral(": ") + (m_repository ? m_repository->lastError() : QString());
    Q_EMIT errorOccurred(m_error);
}

} // namespace NEnergy
