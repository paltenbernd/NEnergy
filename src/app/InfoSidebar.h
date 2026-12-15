// SPDX-FileCopyrightText: 2026 Peter Altenbernd <peter.altenbernd@h-da.de>
// SPDX-License-Identifier: GPL-3.0-or-later

#pragma once

#include "SimulationResult.h"

#include <QFrame>
#include <QGridLayout>
#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>
#include <QWidget>

#include <array>
#include <memory>

namespace NEnergy {

// Right sidebar: collapsible legend and the yearly average gains/savings.
class InfoSidebar : public QWidget
{
    Q_OBJECT

public:
    // Builds the legend and the yearly average panel.
    InfoSidebar();

    // Shows the yearly averages.
    void setAverages(const YearlyAverages &averages);

    // Adapts symbol sizes and margins to the zoom factor.
    void setScale(double scale);

private Q_SLOTS:
    // Shows or hides the legend entries.
    void setLegendExpanded(bool expanded);

private:
    // One row of the legend.
    struct LegendRow {
        std::unique_ptr<QLabel> symbol;
        std::unique_ptr<QLabel> label;
        std::unique_ptr<QLabel> description;
    };

    std::unique_ptr<QVBoxLayout> m_layout;
    std::unique_ptr<QFrame> m_legendPanel;
    std::unique_ptr<QGridLayout> m_legendGrid;
    std::unique_ptr<QPushButton> m_legendToggle;
    std::array<LegendRow, 4> m_legendRows;
    std::unique_ptr<QFrame> m_averagePanel;
    std::unique_ptr<QGridLayout> m_averageGrid;
    std::unique_ptr<QLabel> m_averageTitle;
    std::unique_ptr<QLabel> m_averageGridLabel;
    std::unique_ptr<QLabel> m_gainsLabel;
    std::unique_ptr<QLabel> m_gainsValue;
    std::unique_ptr<QLabel> m_gainsUnit;
    std::unique_ptr<QLabel> m_savingsLabel;
    std::unique_ptr<QLabel> m_savingsValue;
    std::unique_ptr<QLabel> m_savingsUnit;
    double m_scale = 1.0;
};

} // namespace NEnergy
