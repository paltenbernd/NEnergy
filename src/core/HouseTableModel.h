// SPDX-FileCopyrightText: 2026 Peter Altenbernd <peter.altenbernd@h-da.de>
// SPDX-License-Identifier: GPL-3.0-or-later

#pragma once

#include "House.h"

#include <QAbstractTableModel>

#include <optional>

namespace NEnergy {

// Editable table of the house equipment shown on the "House Settings" tab:
// solar panel and heat pump as check boxes, EVs and persons as numbers and
// the solar system (peak power, roof tilt, orientation, resulting yield
// factor), and the individual provider price and feed-in tariff (empty =
// default) as text.
class HouseTableModel : public QAbstractTableModel
{
    Q_OBJECT

public:
    // The columns of the table.
    enum Column {
        IdColumn,
        SolarColumn,
        PeakPowerColumn,
        RoofTiltColumn,
        OrientationColumn,
        YieldFactorColumn,
        HeatPumpColumn,
        EvColumn,
        PersonsColumn,
        ProviderPriceColumn,
        FeedInTariffColumn,
        ColumnCount
    };

    // Creates an empty model.
    HouseTableModel();

    // Replaces all houses.
    void setHouses(const HouseList &houses);

    // Returns the edited houses.
    const HouseList &houses() const;

    // Sets the global provider price shown for houses without an own price.
    void setDefaultProviderPrice(double price);

    // Returns the global provider price used for display.
    double defaultProviderPrice() const;

    // Sets the global feed-in tariff shown for houses without an own tariff.
    void setDefaultFeedInTariff(double tariff);

    // Returns the global feed-in tariff used for display.
    double defaultFeedInTariff() const;

    // Sets the global peak power shown for houses without an own value.
    void setDefaultPeakPower(double peakPower);

    // Returns the global peak power used for display.
    double defaultPeakPower() const;

    // Parses an optional number typed by the user (locale or "." decimal
    // separator, units are ignored). An empty text means "use the default";
    // invalid input, negative values and values above maximum are rejected.
    static bool parseOptionalNumber(const QString &text, double maximum, std::optional<double> &number);

    // Parses a price typed by the user (locale or "." decimal separator).
    // An empty text means "use the default"; invalid or negative input and
    // prices above 10 €/kWh are rejected.
    static bool parsePrice(const QString &text, std::optional<double> &price);

    // Returns the number of houses.
    int rowCount(const QModelIndex &parent = QModelIndex()) const override;

    // Returns the number of columns.
    int columnCount(const QModelIndex &parent = QModelIndex()) const override;

    // Returns display, edit, check state and alignment data.
    QVariant data(const QModelIndex &index, int role = Qt::DisplayRole) const override;

    // Applies an edit; persons must be >= 1 and EVs >= 0.
    bool setData(const QModelIndex &index, const QVariant &value, int role = Qt::EditRole) override;

    // Returns the translated column titles.
    QVariant headerData(int section, Qt::Orientation orientation, int role = Qt::DisplayRole) const override;

    // Makes the check box and number cells editable.
    Qt::ItemFlags flags(const QModelIndex &index) const override;

private:
    HouseList m_houses;
    double m_defaultProviderPrice = 0.40;
    double m_defaultFeedInTariff = 0.077;
    double m_defaultPeakPower = 10.0;
};

} // namespace NEnergy
