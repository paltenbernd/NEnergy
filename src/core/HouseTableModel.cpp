// SPDX-FileCopyrightText: 2026 Peter Altenbernd <peter.altenbernd@h-da.de>
// SPDX-License-Identifier: GPL-3.0-or-later

#include "HouseTableModel.h"

#include "Formatting.h"

#include <QLocale>

#include <cmath>

namespace NEnergy {

// Creates an empty model.
HouseTableModel::HouseTableModel() = default;

// Resets the model with a new list.
void HouseTableModel::setHouses(const HouseList &houses)
{
    beginResetModel();
    m_houses = houses;
    endResetModel();
}

// Returns the (edited) houses.
const HouseList &HouseTableModel::houses() const
{
    return m_houses;
}

// Stores the global provider price and refreshes the price column.
void HouseTableModel::setDefaultProviderPrice(double price)
{
    m_defaultProviderPrice = price;
    if (rowCount() > 0) {
        Q_EMIT dataChanged(index(0, ProviderPriceColumn), index(rowCount() - 1, ProviderPriceColumn));
    }
}

// Returns the global provider price.
double HouseTableModel::defaultProviderPrice() const
{
    return m_defaultProviderPrice;
}

// Stores the global feed-in tariff and refreshes the tariff column.
void HouseTableModel::setDefaultFeedInTariff(double tariff)
{
    m_defaultFeedInTariff = tariff;
    if (rowCount() > 0) {
        Q_EMIT dataChanged(index(0, FeedInTariffColumn), index(rowCount() - 1, FeedInTariffColumn));
    }
}

// Returns the global feed-in tariff.
double HouseTableModel::defaultFeedInTariff() const
{
    return m_defaultFeedInTariff;
}

// Stores the global peak power and refreshes the peak power column.
void HouseTableModel::setDefaultPeakPower(double peakPower)
{
    m_defaultPeakPower = peakPower;
    if (rowCount() > 0) {
        Q_EMIT dataChanged(index(0, PeakPowerColumn), index(rowCount() - 1, PeakPowerColumn));
    }
}

// Returns the global peak power.
double HouseTableModel::defaultPeakPower() const
{
    return m_defaultPeakPower;
}

// Accepts "", "0,35" (locale) and "0.35" with or without unit; rejects
// negative values and values above the maximum.
bool HouseTableModel::parseOptionalNumber(const QString &text, double maximum, std::optional<double> &number)
{
    QString trimmed = text.trimmed();
    for (const QString &unit : {QStringLiteral("€/kWh"), QStringLiteral("kWp"), QStringLiteral("%"),
                                QStringLiteral("°"), QStringLiteral("€")}) {
        trimmed.remove(unit);
    }
    trimmed = trimmed.trimmed();
    if (trimmed.isEmpty()) {
        number.reset();
        return true;
    }
    bool ok = false;
    double value = QLocale().toDouble(trimmed, &ok);
    if (!ok) {
        value = QLocale::c().toDouble(trimmed, &ok);
    }
    if (!ok) {
        QString swapped = trimmed;
        swapped.replace(QLatin1Char(','), QLatin1Char('.'));
        value = QLocale::c().toDouble(swapped, &ok);
    }
    if (!ok || value < 0.0 || value > maximum) {
        return false;
    }
    number = value;
    return true;
}

// Prices: up to 10 €/kWh.
bool HouseTableModel::parsePrice(const QString &text, std::optional<double> &price)
{
    return parseOptionalNumber(text, 10.0, price);
}

// One row per house.
int HouseTableModel::rowCount(const QModelIndex &parent) const
{
    return parent.isValid() ? 0 : static_cast<int>(m_houses.size());
}

// Eleven columns.
int HouseTableModel::columnCount(const QModelIndex &parent) const
{
    return parent.isValid() ? 0 : ColumnCount;
}

// Provides the cell contents for the view and the editors.
QVariant HouseTableModel::data(const QModelIndex &index, int role) const
{
    if (!index.isValid() || index.row() < 0 || index.row() >= rowCount()) {
        return QVariant();
    }
    const House &house = m_houses[static_cast<std::size_t>(index.row())];
    if (role == Qt::TextAlignmentRole) {
        return QVariant::fromValue(Qt::AlignCenter);
    }
    switch (index.column()) {
    case IdColumn:
        if (role == Qt::DisplayRole) {
            return house.id;
        }
        break;
    case SolarColumn:
        if (role == Qt::CheckStateRole) {
            return house.hasSolar ? Qt::Checked : Qt::Unchecked;
        }
        break;
    case PeakPowerColumn:
        if (role == Qt::DisplayRole) {
            if (!house.hasSolar) {
                return QStringLiteral("\u2013");
            }
            return house.peakPower.has_value()
                       ? Formatting::number(*house.peakPower, 1)
                       : tr("%1 (default)").arg(Formatting::number(m_defaultPeakPower, 1));
        }
        if (role == Qt::EditRole) {
            return house.peakPower.has_value() ? Formatting::number(*house.peakPower, 1) : QString();
        }
        if (role == Qt::ToolTipRole) {
            return house.hasSolar ? tr("Peak power of the solar system in kWp. Leave the field empty to use the "
                                       "default peak power of the calculation settings. The generation is "
                                       "proportional to the peak power.")
                                  : tr("Only houses with solar panels have a solar system.");
        }
        break;
    case RoofTiltColumn:
        if (role == Qt::DisplayRole) {
            if (!house.hasSolar) {
                return QStringLiteral("\u2013");
            }
            return Formatting::number(house.roofTilt, 0) + QStringLiteral("\u00b0");
        }
        if (role == Qt::EditRole) {
            return static_cast<int>(std::lround(house.roofTilt));
        }
        if (role == Qt::ToolTipRole) {
            return tr("Roof tilt of the solar panels in degrees (0\u00b0 = flat, 90\u00b0 = vertical). Together "
                      "with the orientation it determines the yield factor.");
        }
        break;
    case OrientationColumn:
        if (role == Qt::DisplayRole) {
            return house.hasSolar ? SolarOrientation::displayName(house.orientation) : QStringLiteral("\u2013");
        }
        if (role == Qt::EditRole) {
            return SolarOrientation::code(house.orientation);
        }
        if (role == Qt::ToolTipRole) {
            return tr("Compass direction the roof faces. Together with the roof tilt it determines the yield "
                      "factor.");
        }
        break;
    case YieldFactorColumn:
        if (role == Qt::DisplayRole) {
            return house.hasSolar ? Formatting::number(house.yieldFactorPercent(), 1) + QStringLiteral(" %")
                                  : QStringLiteral("\u2013");
        }
        if (role == Qt::ToolTipRole) {
            return tr("Yield of the solar system relative to the optimum (south, 30–40° tilt = 100 %). "
                      "The daily generation is multiplied by this percentage.");
        }
        break;
    case HeatPumpColumn:
        if (role == Qt::CheckStateRole) {
            return house.hasHeatPump ? Qt::Checked : Qt::Unchecked;
        }
        break;
    case EvColumn:
        if (role == Qt::DisplayRole || role == Qt::EditRole) {
            return house.evCount;
        }
        break;
    case PersonsColumn:
        if (role == Qt::DisplayRole || role == Qt::EditRole) {
            return house.persons;
        }
        break;
    case ProviderPriceColumn:
        if (role == Qt::DisplayRole) {
            return house.providerPrice.has_value()
                       ? Formatting::number(*house.providerPrice, 3)
                       : tr("%1 (default)").arg(Formatting::number(m_defaultProviderPrice, 3));
        }
        if (role == Qt::EditRole) {
            return house.providerPrice.has_value() ? Formatting::number(*house.providerPrice, 3) : QString();
        }
        if (role == Qt::ToolTipRole) {
            return tr("Price this household pays its external provider in €/kWh. Leave the field empty to use "
                      "the default provider price of the calculation settings.");
        }
        break;
    case FeedInTariffColumn:
        if (role == Qt::DisplayRole) {
            if (!house.hasSolar) {
                return QStringLiteral("\u2013");
            }
            return house.feedInTariff.has_value()
                       ? Formatting::number(*house.feedInTariff, 4)
                       : tr("%1 (default)").arg(Formatting::number(m_defaultFeedInTariff, 4));
        }
        if (role == Qt::EditRole) {
            return house.feedInTariff.has_value() ? Formatting::number(*house.feedInTariff, 4) : QString();
        }
        if (role == Qt::ToolTipRole) {
            return house.hasSolar
                       ? tr("EEG feed-in tariff of this solar system in €/kWh, paid for surplus energy that the "
                            "neighbourhood does not buy. Energy sold to the neighbourhood always earns the global "
                            "grid seller price. Leave the field empty to use the default feed-in tariff of the "
                            "calculation settings.")
                       : tr("Only houses with solar panels feed energy into the grid.");
        }
        break;
    default:
        break;
    }
    return QVariant();
}

// Validates and stores an edit, then notifies the view.
bool HouseTableModel::setData(const QModelIndex &index, const QVariant &value, int role)
{
    if (!index.isValid() || index.row() < 0 || index.row() >= rowCount()) {
        return false;
    }
    House &house = m_houses[static_cast<std::size_t>(index.row())];
    bool changed = false;
    switch (index.column()) {
    case SolarColumn:
        if (role == Qt::CheckStateRole) {
            house.hasSolar = value.toInt() == Qt::Checked;
            changed = true;
            // The solar system cells and the feed-in tariff depend on the solar panel.
            Q_EMIT dataChanged(this->index(index.row(), PeakPowerColumn),
                               this->index(index.row(), YieldFactorColumn));
            Q_EMIT dataChanged(this->index(index.row(), FeedInTariffColumn),
                               this->index(index.row(), FeedInTariffColumn));
        }
        break;
    case PeakPowerColumn:
        if (role == Qt::EditRole) {
            std::optional<double> peakPower;
            if (!house.hasSolar || !parseOptionalNumber(value.toString(), 1000.0, peakPower)) {
                return false;
            }
            house.peakPower = peakPower;
            changed = true;
        }
        break;
    case RoofTiltColumn:
    case OrientationColumn:
        if (role == Qt::EditRole) {
            if (!house.hasSolar) {
                return false;
            }
            if (index.column() == RoofTiltColumn) {
                bool ok = false;
                const double tilt = value.toDouble(&ok);
                if (!ok || tilt < SolarOrientation::MinimumTilt || tilt > SolarOrientation::MaximumTilt) {
                    return false;
                }
                house.roofTilt = tilt;
            } else {
                const std::optional<Orientation> orientation = SolarOrientation::fromCode(value.toString());
                if (!orientation.has_value()) {
                    return false;
                }
                house.orientation = *orientation;
            }
            changed = true;
            // The yield factor follows tilt and orientation.
            Q_EMIT dataChanged(this->index(index.row(), YieldFactorColumn),
                               this->index(index.row(), YieldFactorColumn));
        }
        break;
    case HeatPumpColumn:
        if (role == Qt::CheckStateRole) {
            house.hasHeatPump = value.toInt() == Qt::Checked;
            changed = true;
        }
        break;
    case EvColumn:
        if (role == Qt::EditRole) {
            bool ok = false;
            const int count = value.toInt(&ok);
            if (!ok || count < 0) {
                return false;
            }
            house.evCount = count;
            changed = true;
        }
        break;
    case PersonsColumn:
        if (role == Qt::EditRole) {
            bool ok = false;
            const int count = value.toInt(&ok);
            if (!ok || count < 1) {
                return false;
            }
            house.persons = count;
            changed = true;
        }
        break;
    case ProviderPriceColumn:
    case FeedInTariffColumn:
        if (role == Qt::EditRole) {
            if (index.column() == FeedInTariffColumn && !house.hasSolar) {
                return false;
            }
            std::optional<double> price;
            if (!parsePrice(value.toString(), price)) {
                return false;
            }
            if (index.column() == ProviderPriceColumn) {
                house.providerPrice = price;
            } else {
                house.feedInTariff = price;
            }
            changed = true;
        }
        break;
    default:
        break;
    }
    if (changed) {
        Q_EMIT dataChanged(index, index, {role, Qt::DisplayRole});
    }
    return changed;
}

// Column titles of the original "House Settings" table.
QVariant HouseTableModel::headerData(int section, Qt::Orientation orientation, int role) const
{
    if (role != Qt::DisplayRole || orientation != Qt::Horizontal) {
        return QAbstractTableModel::headerData(section, orientation, role);
    }
    switch (section) {
    case IdColumn: return tr("House");
    case SolarColumn: return tr("Solar");
    case PeakPowerColumn: return tr("Peak Power (kWp)");
    case RoofTiltColumn: return tr("Roof Tilt");
    case OrientationColumn: return tr("Orientation");
    case YieldFactorColumn: return tr("Yield Factor");
    case HeatPumpColumn: return tr("Heat Pump");
    case EvColumn: return tr("EVs");
    case PersonsColumn: return tr("People");
    case ProviderPriceColumn: return tr("Provider Price (€/kWh)");
    case FeedInTariffColumn: return tr("Feed-in Tariff (€/kWh)");
    default: return QVariant();
    }
}

// The id is read-only, the other columns are editable.
Qt::ItemFlags HouseTableModel::flags(const QModelIndex &index) const
{
    if (!index.isValid()) {
        return Qt::NoItemFlags;
    }
    Qt::ItemFlags itemFlags = Qt::ItemIsEnabled | Qt::ItemIsSelectable;
    switch (index.column()) {
    case SolarColumn:
    case HeatPumpColumn:
        itemFlags |= Qt::ItemIsUserCheckable;
        break;
    case EvColumn:
    case PersonsColumn:
    case ProviderPriceColumn:
        itemFlags |= Qt::ItemIsEditable;
        break;
    case FeedInTariffColumn:
    case PeakPowerColumn:
    case RoofTiltColumn:
    case OrientationColumn:
        // Solar system values only exist for houses with solar panels.
        if (index.row() >= 0 && index.row() < rowCount() && m_houses[static_cast<std::size_t>(index.row())].hasSolar) {
            itemFlags |= Qt::ItemIsEditable;
        }
        break;
    default:
        break;
    }
    return itemFlags;
}

} // namespace NEnergy
