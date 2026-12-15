// SPDX-FileCopyrightText: 2026 Peter Altenbernd <peter.altenbernd@h-da.de>
// SPDX-License-Identifier: GPL-3.0-or-later

#include "SummaryPanel.h"

#include "Formatting.h"
#include "Theme.h"
#include "UiHelpers.h"

namespace NEnergy {

// Creates tabs, labels and the grid layout of the panel.
SummaryPanel::SummaryPanel()
    : m_layout(std::make_unique<QVBoxLayout>())
    , m_tabBar(std::make_unique<QWidget>())
    , m_tabLayout(std::make_unique<QHBoxLayout>())
    , m_currentTab(std::make_unique<QPushButton>(tr("Current")))
    , m_accumulatedTab(std::make_unique<QPushButton>(tr("Accumulated")))
    , m_tabs(std::make_unique<QButtonGroup>())
    , m_panel(UiHelpers::panel())
    , m_grid(std::make_unique<QGridLayout>())
    , m_title(UiHelpers::label(QStringLiteral("panelTitle"), tr("NEIGHBORHOOD SUMMARY")))
    , m_gridLabel(UiHelpers::label(QStringLiteral("gridSubtitle"), tr("Grid")))
    , m_generationIcon(UiHelpers::label(QStringLiteral("iconGeneration")))
    , m_generationLabel(UiHelpers::label(QStringLiteral("itemLabel")))
    , m_generationValue(UiHelpers::label(QStringLiteral("valueGeneration"), QStringLiteral("-")))
    , m_generationUnit(UiHelpers::label(QStringLiteral("unit"), QStringLiteral("kWh")))
    , m_consumptionIcon(UiHelpers::label(QStringLiteral("iconConsumption")))
    , m_consumptionLabel(UiHelpers::label(QStringLiteral("itemLabel")))
    , m_consumptionValue(UiHelpers::label(QStringLiteral("valueConsumption"), QStringLiteral("-")))
    , m_consumptionUnit(UiHelpers::label(QStringLiteral("unit"), QStringLiteral("kWh")))
    , m_separator(UiHelpers::divider(Qt::Horizontal))
    , m_netFlowLabel(UiHelpers::label(QStringLiteral("itemLabel"), tr("Net Flow")))
    , m_netFlowValue(UiHelpers::label(QStringLiteral("valuePositive"), QStringLiteral("-.--")))
    , m_netFlowUnit(UiHelpers::label(QStringLiteral("unit"), QStringLiteral("kWh")))
    , m_hint(UiHelpers::label(QStringLiteral("hint"),
                              tr("No house is part of the grid yet. Click on houses on the map or use "
                                 "\u201cOpt all in\u201d to start the calculation.")))
{
    setLayout(m_layout.get());
    m_layout->setContentsMargins(0, 0, 0, 0);
    m_layout->setSpacing(0);

    m_tabBar->setProperty("role", QStringLiteral("tabBar"));
    m_tabBar->setAttribute(Qt::WA_StyledBackground, true);
    m_tabBar->setLayout(m_tabLayout.get());
    m_tabLayout->setContentsMargins(0, 0, 0, 0);
    m_tabLayout->setSpacing(0);
    UiHelpers::configureTab(*m_currentTab);
    UiHelpers::configureTab(*m_accumulatedTab);
    m_tabLayout->addWidget(m_currentTab.get());
    m_tabLayout->addWidget(m_accumulatedTab.get());
    m_tabs->addButton(m_currentTab.get());
    m_tabs->addButton(m_accumulatedTab.get());
    m_tabs->setExclusive(true);
    m_currentTab->setChecked(true);
    m_layout->addWidget(m_tabBar.get(), 0, Qt::AlignLeft);

    m_panel->setLayout(m_grid.get());
    m_gridLabel->setToolTip(tr("The grid represents all connected houses sharing power in the neighborhood energy network."));
    m_grid->addWidget(m_title.get(), 0, 0, 1, 2);
    m_grid->addWidget(m_gridLabel.get(), 0, 2, 1, 2, Qt::AlignRight | Qt::AlignVCenter);
    m_grid->addWidget(m_generationIcon.get(), 1, 0);
    m_grid->addWidget(m_generationLabel.get(), 1, 1);
    m_grid->addWidget(m_generationValue.get(), 1, 2, Qt::AlignRight);
    m_grid->addWidget(m_generationUnit.get(), 1, 3);
    m_grid->addWidget(m_consumptionIcon.get(), 2, 0);
    m_grid->addWidget(m_consumptionLabel.get(), 2, 1);
    m_grid->addWidget(m_consumptionValue.get(), 2, 2, Qt::AlignRight);
    m_grid->addWidget(m_consumptionUnit.get(), 2, 3);
    m_grid->addWidget(m_separator.get(), 3, 0, 1, 4);
    m_grid->addWidget(m_netFlowLabel.get(), 4, 0, 1, 2);
    m_grid->addWidget(m_netFlowValue.get(), 4, 2, Qt::AlignRight);
    m_grid->addWidget(m_netFlowUnit.get(), 4, 3);
    m_hint->setWordWrap(true);
    m_grid->addWidget(m_hint.get(), 5, 0, 1, 4);
    m_grid->setColumnStretch(1, 1);
    m_generationIcon->setAlignment(Qt::AlignCenter);
    m_consumptionIcon->setAlignment(Qt::AlignCenter);
    m_layout->addWidget(m_panel.get());

    connect(m_tabs.get(), &QButtonGroup::buttonClicked, this, &SummaryPanel::refresh);
    setScale(1.0);
    refresh();
}

// Stores the day and updates the labels.
void SummaryPanel::setPanel(const DayPanel &panel)
{
    m_data = panel;
    refresh();
}

// Stores the number of grid houses and updates the hint.
void SummaryPanel::setGridHouseCount(int count)
{
    m_gridHouseCount = count;
    refresh();
}

// Scales the icon boxes and spacing.
void SummaryPanel::setScale(double scale)
{
    const int box = Theme::px(34, scale);
    const int image = Theme::px(22, scale);
    const qreal ratio = devicePixelRatioF();
    m_generationIcon->setFixedSize(box, box);
    m_consumptionIcon->setFixedSize(box, box);
    m_generationIcon->setPixmap(UiHelpers::icon(QStringLiteral(":/images/generation.png"), image, ratio));
    m_consumptionIcon->setPixmap(UiHelpers::icon(QStringLiteral(":/images/consumption.png"), image, ratio));
    const int margin = Theme::px(16, scale);
    m_grid->setContentsMargins(margin, Theme::px(12, scale), margin, Theme::px(14, scale));
    m_grid->setHorizontalSpacing(Theme::px(10, scale));
    m_grid->setVerticalSpacing(Theme::px(10, scale));
    setFixedWidth(Theme::px(350, scale));
}

// Displays "current" or "accumulated" values like the original panel.
void SummaryPanel::refresh()
{
    const bool current = m_currentTab->isChecked();
    m_hint->setVisible(m_gridHouseCount == 0);
    m_generationLabel->setText(current ? tr("Current Generation") : tr("Total Generation"));
    m_consumptionLabel->setText(current ? tr("Current Consumption") : tr("Total Consumption"));
    if (!m_data.valid) {
        m_generationValue->setText(QStringLiteral("-"));
        m_consumptionValue->setText(QStringLiteral("-"));
        m_netFlowValue->setText(QStringLiteral("-.--"));
        return;
    }
    const double generation = current ? m_data.totalGeneration : m_data.accumulatedTotalGeneration;
    const double consumption = current ? m_data.totalConsumption : m_data.accumulatedTotalConsumption;
    const double netFlow = current ? m_data.netFlow : m_data.accumulatedNetFlow;
    m_generationValue->setText(Formatting::number(generation, 1));
    m_consumptionValue->setText(Formatting::number(consumption, 1));
    m_netFlowValue->setText(Formatting::number(netFlow, 1));
    UiHelpers::setRole(*m_netFlowValue, netFlow >= 0.0 ? QStringLiteral("valuePositive") : QStringLiteral("valueNegative"));
}

} // namespace NEnergy
