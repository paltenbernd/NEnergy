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

// "NEIGHBORHOOD SUMMARY": generation, consumption and net flow of the grid,
// either for the current day or accumulated since January 1st.
class SummaryPanel : public QWidget
{
    Q_OBJECT

public:
    // Builds the panel with its "Current" / "Accumulated" tabs.
    SummaryPanel();

    // Shows the values of a day.
    void setPanel(const DayPanel &panel);

    // Tells the panel how many houses take part in the grid; with none, a
    // hint explains how to add houses instead of showing bare zeros.
    void setGridHouseCount(int count);

    // Adapts icon sizes and margins to the zoom factor.
    void setScale(double scale);

private Q_SLOTS:
    // Re-renders the values after the tab was changed.
    void refresh();

private:
    std::unique_ptr<QVBoxLayout> m_layout;
    std::unique_ptr<QWidget> m_tabBar;
    std::unique_ptr<QHBoxLayout> m_tabLayout;
    std::unique_ptr<QPushButton> m_currentTab;
    std::unique_ptr<QPushButton> m_accumulatedTab;
    std::unique_ptr<QButtonGroup> m_tabs;
    std::unique_ptr<QFrame> m_panel;
    std::unique_ptr<QGridLayout> m_grid;
    std::unique_ptr<QLabel> m_title;
    std::unique_ptr<QLabel> m_gridLabel;
    std::unique_ptr<QLabel> m_generationIcon;
    std::unique_ptr<QLabel> m_generationLabel;
    std::unique_ptr<QLabel> m_generationValue;
    std::unique_ptr<QLabel> m_generationUnit;
    std::unique_ptr<QLabel> m_consumptionIcon;
    std::unique_ptr<QLabel> m_consumptionLabel;
    std::unique_ptr<QLabel> m_consumptionValue;
    std::unique_ptr<QLabel> m_consumptionUnit;
    std::unique_ptr<QFrame> m_separator;
    std::unique_ptr<QLabel> m_netFlowLabel;
    std::unique_ptr<QLabel> m_netFlowValue;
    std::unique_ptr<QLabel> m_netFlowUnit;
    std::unique_ptr<QLabel> m_hint;
    DayPanel m_data;
    int m_gridHouseCount = 0;
};

} // namespace NEnergy
