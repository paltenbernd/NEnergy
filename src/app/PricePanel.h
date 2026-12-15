// SPDX-FileCopyrightText: 2026 Peter Altenbernd <peter.altenbernd@h-da.de>
// SPDX-License-Identifier: GPL-3.0-or-later

#pragma once

#include "SimulationResult.h"

#include <QButtonGroup>
#include <QFrame>
#include <QGridLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>
#include <QWidget>

#include <memory>

namespace NEnergy {

// Price cards of the left sidebar: current and average grid price for
// buyers or sellers, plus the average provider price (buyers only).
class PricePanel : public QWidget
{
    Q_OBJECT

public:
    // Builds the cards and the "Buyer" / "Seller" tabs.
    PricePanel();

    // Shows the prices of a day and the yearly averages.
    void setData(const DayPanel &panel, const YearlyAverages &averages);

    // Tells the panel whether the grid has a seller and a buyer; without
    // them no prices exist and a hint explains why.
    void setGridState(int gridHouseCount, bool validGrid);

    // Adapts icon sizes and margins to the zoom factor.
    void setScale(double scale);

private Q_SLOTS:
    // Re-renders after the tab was changed.
    void refresh();

private:
    // Fills a trend line (icon + "x % above/below ...").
    void showTrend(QLabel &icon, QLabel &text, double difference, bool reverseColors, const QString &target);

    std::unique_ptr<QVBoxLayout> m_layout;
    std::unique_ptr<QWidget> m_tabBar;
    std::unique_ptr<QHBoxLayout> m_tabLayout;
    std::unique_ptr<QPushButton> m_buyerTab;
    std::unique_ptr<QPushButton> m_sellerTab;
    std::unique_ptr<QButtonGroup> m_tabs;

    std::unique_ptr<QFrame> m_currentCard;
    std::unique_ptr<QGridLayout> m_currentGrid;
    std::unique_ptr<QLabel> m_euroIcon;
    std::unique_ptr<QLabel> m_currentTitle;
    std::unique_ptr<QLabel> m_currentGridLabel;
    std::unique_ptr<QLabel> m_currentValue;
    std::unique_ptr<QLabel> m_currentUnit;
    std::unique_ptr<QLabel> m_currentTrendIcon;
    std::unique_ptr<QLabel> m_currentTrend;

    std::unique_ptr<QFrame> m_averageCard;
    std::unique_ptr<QGridLayout> m_averageGrid;
    std::unique_ptr<QLabel> m_averageTitle;
    std::unique_ptr<QLabel> m_averageGridLabel;
    std::unique_ptr<QLabel> m_averageValue;
    std::unique_ptr<QLabel> m_averageUnit;
    std::unique_ptr<QLabel> m_averageTrendIcon;
    std::unique_ptr<QLabel> m_averageTrend;

    std::unique_ptr<QFrame> m_providerCard;
    std::unique_ptr<QGridLayout> m_providerGrid;
    std::unique_ptr<QLabel> m_providerTitle;
    std::unique_ptr<QLabel> m_providerLabel;
    std::unique_ptr<QLabel> m_providerValue;
    std::unique_ptr<QLabel> m_providerUnit;
    std::unique_ptr<QLabel> m_hint;
    int m_gridHouseCount = 0;
    bool m_validGrid = false;

    DayPanel m_panel;
    YearlyAverages m_averages;
    double m_scale = 1.0;
};

} // namespace NEnergy
