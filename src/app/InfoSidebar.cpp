// SPDX-FileCopyrightText: 2026 Peter Altenbernd <peter.altenbernd@h-da.de>
// SPDX-License-Identifier: GPL-3.0-or-later

#include "InfoSidebar.h"

#include "Formatting.h"
#include "Theme.h"
#include "UiHelpers.h"

namespace NEnergy {

// Creates the legend rows and the yearly average panel.
InfoSidebar::InfoSidebar()
    : m_layout(std::make_unique<QVBoxLayout>())
    , m_legendPanel(UiHelpers::panel())
    , m_legendGrid(std::make_unique<QGridLayout>())
    , m_legendToggle(std::make_unique<QPushButton>())
    , m_averagePanel(UiHelpers::panel())
    , m_averageGrid(std::make_unique<QGridLayout>())
    , m_averageTitle(UiHelpers::label(QStringLiteral("panelTitle"), tr("YEARLY AVERAGE")))
    , m_averageGridLabel(UiHelpers::label(QStringLiteral("gridSubtitle"), tr("Grid")))
    , m_gainsLabel(UiHelpers::label(QStringLiteral("itemLabel"), tr("Gains")))
    , m_gainsValue(UiHelpers::label(QStringLiteral("valueMoney"), QStringLiteral("-.--")))
    , m_gainsUnit(UiHelpers::label(QStringLiteral("unit"), tr("€/yr")))
    , m_savingsLabel(UiHelpers::label(QStringLiteral("itemLabel"), tr("Savings")))
    , m_savingsValue(UiHelpers::label(QStringLiteral("valueMoney"), QStringLiteral("-.--")))
    , m_savingsUnit(UiHelpers::label(QStringLiteral("unit"), tr("€/yr")))
{
    setLayout(m_layout.get());
    m_layout->setContentsMargins(0, 0, 0, 0);

    const std::array<QString, 4> labels = {tr("Opted out"), tr("Opted in"), tr("House with solar panel"),
                                           tr("Power line")};
    const std::array<QString, 4> descriptions = {tr("Not participating in grid"), tr("Participating in grid"),
                                                 tr("Generation visible on hover"), tr("Neighborhood energy grid")};
    m_legendPanel->setLayout(m_legendGrid.get());
    m_legendToggle->setProperty("role", QStringLiteral("legendToggle"));
    m_legendToggle->setCheckable(true);
    m_legendToggle->setCursor(Qt::PointingHandCursor);
    m_legendToggle->setFocusPolicy(Qt::TabFocus);
    m_legendGrid->addWidget(m_legendToggle.get(), 0, 0, 1, 2);
    for (std::size_t index = 0; index < m_legendRows.size(); ++index) {
        LegendRow &row = m_legendRows[index];
        row.symbol = std::make_unique<QLabel>();
        row.label = UiHelpers::label(QStringLiteral("legendLabel"), labels[index]);
        row.description = UiHelpers::label(QStringLiteral("smallLabel"), descriptions[index]);
        const int gridRow = 1 + static_cast<int>(index) * 2;
        m_legendGrid->addWidget(row.symbol.get(), gridRow, 0, 2, 1, Qt::AlignCenter);
        m_legendGrid->addWidget(row.label.get(), gridRow, 1, Qt::AlignBottom);
        m_legendGrid->addWidget(row.description.get(), gridRow + 1, 1, Qt::AlignTop);
    }
    m_legendGrid->setColumnStretch(1, 1);
    m_layout->addWidget(m_legendPanel.get());

    m_averagePanel->setLayout(m_averageGrid.get());
    m_averageGridLabel->setToolTip(
        tr("The grid represents all connected houses sharing power in the neighborhood energy network."));
    m_gainsLabel->setToolTip(tr("Average yearly gains of a house with solar panels in the grid"));
    m_savingsLabel->setToolTip(tr("Average yearly savings of a house without solar panels in the grid"));
    m_averageGrid->addWidget(m_averageTitle.get(), 0, 0, 1, 2);
    m_averageGrid->addWidget(m_averageGridLabel.get(), 0, 2, Qt::AlignRight | Qt::AlignVCenter);
    m_averageGrid->addWidget(m_gainsLabel.get(), 1, 0);
    m_averageGrid->addWidget(m_gainsValue.get(), 1, 1, Qt::AlignRight);
    m_averageGrid->addWidget(m_gainsUnit.get(), 1, 2);
    m_averageGrid->addWidget(m_savingsLabel.get(), 2, 0);
    m_averageGrid->addWidget(m_savingsValue.get(), 2, 1, Qt::AlignRight);
    m_averageGrid->addWidget(m_savingsUnit.get(), 2, 2);
    m_averageGrid->setColumnStretch(0, 1);
    m_layout->addWidget(m_averagePanel.get());

    connect(m_legendToggle.get(), &QPushButton::toggled, this, &InfoSidebar::setLegendExpanded);
    setScale(1.0);
    setLegendExpanded(false);
}

// Two decimals, "-.--" if not available.
void InfoSidebar::setAverages(const YearlyAverages &averages)
{
    m_gainsValue->setText(Formatting::number(averages.averageGainsSolarPerYear, 2));
    m_savingsValue->setText(Formatting::number(averages.averageSavingsNonSolarPerYear, 2));
}

// Renders the legend symbols at the zoomed size.
void InfoSidebar::setScale(double scale)
{
    m_scale = scale;
    const qreal ratio = devicePixelRatioF();
    const int symbol = Theme::px(30, scale);
    m_legendRows[0].symbol->setPixmap(UiHelpers::houseSymbol(QColor(0xd9, 0xd9, 0xd9), false, symbol, ratio));
    m_legendRows[1].symbol->setPixmap(UiHelpers::houseSymbol(QColor(0x82, 0x82, 0x82), false, symbol, ratio));
    m_legendRows[2].symbol->setPixmap(UiHelpers::houseSymbol(QColor(0xd9, 0xd9, 0xd9), true, symbol, ratio));
    m_legendRows[3].symbol->setPixmap(UiHelpers::powerLineSymbol(symbol, ratio));
    const int margin = Theme::px(16, scale);
    m_legendGrid->setContentsMargins(margin, Theme::px(12, scale), margin, Theme::px(12, scale));
    m_legendGrid->setHorizontalSpacing(Theme::px(12, scale));
    m_legendGrid->setVerticalSpacing(Theme::px(2, scale));
    m_averageGrid->setContentsMargins(margin, Theme::px(12, scale), margin, Theme::px(14, scale));
    m_averageGrid->setHorizontalSpacing(Theme::px(8, scale));
    m_averageGrid->setVerticalSpacing(Theme::px(8, scale));
    m_layout->setSpacing(Theme::px(14, scale));
    setFixedWidth(Theme::px(280, scale));
}

// Collapses or expands the legend like the <details> element of the original.
void InfoSidebar::setLegendExpanded(bool expanded)
{
    m_legendToggle->setText(tr("LEGEND") + (expanded ? QStringLiteral("   −") : QStringLiteral("   +")));
    for (LegendRow &row : m_legendRows) {
        row.symbol->setVisible(expanded);
        row.label->setVisible(expanded);
        row.description->setVisible(expanded);
    }
}

} // namespace NEnergy
