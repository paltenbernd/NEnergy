// SPDX-FileCopyrightText: 2026 Peter Altenbernd <peter.altenbernd@h-da.de>
// SPDX-License-Identifier: GPL-3.0-or-later

#include "PricePanel.h"

#include "Formatting.h"
#include "Theme.h"
#include "UiHelpers.h"

#include <cmath>
#include <functional>

namespace NEnergy {

namespace {

// "-.--" for missing prices (0 or the backend's -1), otherwise two decimals.
QString priceText(double value)
{
    if (value == 0.0 || value == -1.0 || std::isnan(value)) {
        return QStringLiteral("-.--");
    }
    return Formatting::number(value, 2);
}

} // namespace

// Creates the three cards and the tab bar.
PricePanel::PricePanel()
    : m_layout(std::make_unique<QVBoxLayout>())
    , m_tabBar(std::make_unique<QWidget>())
    , m_tabLayout(std::make_unique<QHBoxLayout>())
    , m_buyerTab(std::make_unique<QPushButton>(tr("Buyer")))
    , m_sellerTab(std::make_unique<QPushButton>(tr("Seller")))
    , m_tabs(std::make_unique<QButtonGroup>())
    , m_currentCard(UiHelpers::panel())
    , m_currentGrid(std::make_unique<QGridLayout>())
    , m_euroIcon(UiHelpers::label(QStringLiteral("iconEuro")))
    , m_currentTitle(UiHelpers::label(QStringLiteral("panelTitle"), tr("CURRENT PRICE")))
    , m_currentGridLabel(UiHelpers::label(QStringLiteral("gridSubtitle"), tr("Grid")))
    , m_currentValue(UiHelpers::label(QStringLiteral("price"), QStringLiteral("-.--")))
    , m_currentUnit(UiHelpers::label(QStringLiteral("unit"), QStringLiteral("€/kWh")))
    , m_currentTrendIcon(UiHelpers::label(QStringLiteral("trendNeutral")))
    , m_currentTrend(UiHelpers::label(QStringLiteral("trendNeutral")))
    , m_averageCard(UiHelpers::panel())
    , m_averageGrid(std::make_unique<QGridLayout>())
    , m_averageTitle(UiHelpers::label(QStringLiteral("panelTitle"), tr("AVERAGE PRICE")))
    , m_averageGridLabel(UiHelpers::label(QStringLiteral("gridSubtitle"), tr("Grid")))
    , m_averageValue(UiHelpers::label(QStringLiteral("priceAverage"), QStringLiteral("-.--")))
    , m_averageUnit(UiHelpers::label(QStringLiteral("unit"), QStringLiteral("€/kWh")))
    , m_averageTrendIcon(UiHelpers::label(QStringLiteral("trendNeutral")))
    , m_averageTrend(UiHelpers::label(QStringLiteral("trendNeutral")))
    , m_providerCard(UiHelpers::panel())
    , m_providerGrid(std::make_unique<QGridLayout>())
    , m_providerTitle(UiHelpers::label(QStringLiteral("panelTitle"), tr("AVERAGE PRICE")))
    , m_providerLabel(UiHelpers::label(QStringLiteral("gridSubtitle"), tr("Provider")))
    , m_providerValue(UiHelpers::label(QStringLiteral("priceProvider"), QStringLiteral("-.--")))
    , m_providerUnit(UiHelpers::label(QStringLiteral("unit"), QStringLiteral("€/kWh")))
    , m_hint(UiHelpers::label(QStringLiteral("hint")))
{
    setLayout(m_layout.get());
    m_layout->setContentsMargins(0, 0, 0, 0);

    m_tabBar->setProperty("role", QStringLiteral("tabBar"));
    m_tabBar->setAttribute(Qt::WA_StyledBackground, true);
    m_tabBar->setLayout(m_tabLayout.get());
    m_tabLayout->setContentsMargins(0, 0, 0, 0);
    m_tabLayout->setSpacing(0);
    UiHelpers::configureTab(*m_buyerTab);
    UiHelpers::configureTab(*m_sellerTab);
    m_buyerTab->setProperty("tabKind", QStringLiteral("buyer"));
    m_sellerTab->setProperty("tabKind", QStringLiteral("seller"));
    m_buyerTab->setToolTip(tr("Prices for houses without solar panels that buy energy from the grid"));
    m_sellerTab->setToolTip(tr("Prices for houses with solar panels that sell their surplus"));
    m_tabLayout->addWidget(m_buyerTab.get());
    m_tabLayout->addWidget(m_sellerTab.get());
    m_tabs->addButton(m_buyerTab.get());
    m_tabs->addButton(m_sellerTab.get());
    m_tabs->setExclusive(true);
    m_buyerTab->setChecked(true);
    m_layout->addWidget(m_tabBar.get(), 0, Qt::AlignLeft);

    const QString gridTooltip =
        tr("The grid represents all connected houses sharing power in the neighborhood energy network.");
    m_currentGridLabel->setToolTip(gridTooltip);
    m_averageGridLabel->setToolTip(gridTooltip);
    m_providerLabel->setToolTip(
        tr("The price buyers have to pay when not participating in the neighborhood energy network"));

    m_currentCard->setLayout(m_currentGrid.get());
    m_euroIcon->setAlignment(Qt::AlignCenter);
    m_currentGrid->addWidget(m_euroIcon.get(), 0, 0);
    m_currentGrid->addWidget(m_currentTitle.get(), 0, 1, 1, 2);
    m_currentGrid->addWidget(m_currentGridLabel.get(), 0, 3, Qt::AlignRight | Qt::AlignVCenter);
    m_currentGrid->addWidget(m_currentValue.get(), 1, 0, 1, 3, Qt::AlignLeft | Qt::AlignBaseline);
    m_currentGrid->addWidget(m_currentUnit.get(), 1, 3, Qt::AlignLeft | Qt::AlignBaseline);
    m_currentGrid->addWidget(m_currentTrendIcon.get(), 2, 0);
    m_currentGrid->addWidget(m_currentTrend.get(), 2, 1, 1, 3);
    m_hint->setWordWrap(true);
    m_currentGrid->addWidget(m_hint.get(), 3, 0, 1, 4);
    m_currentGrid->setColumnStretch(2, 1);
    m_layout->addWidget(m_currentCard.get());

    m_averageCard->setLayout(m_averageGrid.get());
    m_averageGrid->addWidget(m_averageTitle.get(), 0, 0, 1, 3);
    m_averageGrid->addWidget(m_averageGridLabel.get(), 0, 3, Qt::AlignRight | Qt::AlignVCenter);
    m_averageGrid->addWidget(m_averageValue.get(), 1, 0, 1, 3, Qt::AlignLeft | Qt::AlignBaseline);
    m_averageGrid->addWidget(m_averageUnit.get(), 1, 3, Qt::AlignLeft | Qt::AlignBaseline);
    m_averageGrid->addWidget(m_averageTrendIcon.get(), 2, 0);
    m_averageGrid->addWidget(m_averageTrend.get(), 2, 1, 1, 3);
    m_averageGrid->setColumnStretch(2, 1);
    m_layout->addWidget(m_averageCard.get());

    m_providerCard->setLayout(m_providerGrid.get());
    m_providerGrid->addWidget(m_providerTitle.get(), 0, 0);
    m_providerGrid->addWidget(m_providerLabel.get(), 0, 1, Qt::AlignRight | Qt::AlignVCenter);
    m_providerGrid->addWidget(m_providerValue.get(), 1, 0, Qt::AlignLeft | Qt::AlignBaseline);
    m_providerGrid->addWidget(m_providerUnit.get(), 1, 1, Qt::AlignLeft | Qt::AlignBaseline);
    m_providerGrid->setColumnStretch(0, 1);
    m_layout->addWidget(m_providerCard.get());

    connect(m_tabs.get(), &QButtonGroup::buttonClicked, this, &PricePanel::refresh);
    setScale(1.0);
    refresh();
}

// Stores the data and updates the cards.
void PricePanel::setData(const DayPanel &panel, const YearlyAverages &averages)
{
    m_panel = panel;
    m_averages = averages;
    refresh();
}

// Stores the grid state and updates hint and trends.
void PricePanel::setGridState(int gridHouseCount, bool validGrid)
{
    m_gridHouseCount = gridHouseCount;
    m_validGrid = validGrid;
    refresh();
}

// Scales the euro icon and the margins.
void PricePanel::setScale(double scale)
{
    m_scale = scale;
    const int box = Theme::px(30, scale);
    m_euroIcon->setFixedSize(box, box);
    m_euroIcon->setPixmap(UiHelpers::icon(QStringLiteral(":/images/euro.png"), Theme::px(18, scale), devicePixelRatioF()));
    const int margin = Theme::px(16, scale);
    for (const std::reference_wrapper<QGridLayout> grid :
         {std::ref(*m_currentGrid), std::ref(*m_averageGrid), std::ref(*m_providerGrid)}) {
        grid.get().setContentsMargins(margin, Theme::px(12, scale), margin, Theme::px(12, scale));
        grid.get().setHorizontalSpacing(Theme::px(8, scale));
        grid.get().setVerticalSpacing(Theme::px(6, scale));
    }
    m_layout->setSpacing(Theme::px(10, scale));
    m_currentTrendIcon->setFixedSize(Theme::px(18, scale), Theme::px(18, scale));
    m_averageTrendIcon->setFixedSize(Theme::px(18, scale), Theme::px(18, scale));
    setFixedWidth(Theme::px(350, scale));
    refresh();
}

// Chooses buyer or seller values as the original PriceCards component does.
void PricePanel::refresh()
{
    const bool buyer = m_buyerTab->isChecked();
    const double current = buyer ? m_panel.currentGridPriceBuyer : m_panel.currentGridPriceSeller;
    const double currentDifference =
        buyer ? m_panel.currentVsAveragePriceDifferenceBuyer : m_panel.currentVsAveragePriceDifferenceSeller;
    const double average = buyer ? m_averages.averagePriceBuyer : m_averages.averagePriceSeller;
    const double averageDifference = buyer ? m_averages.averageVsProviderPriceDifferenceBuyer
                                           : m_averages.averageVsProviderPriceDifferenceSeller;

    m_currentValue->setText(m_panel.valid ? priceText(current) : QStringLiteral("-.--"));
    showTrend(*m_currentTrendIcon, *m_currentTrend, m_panel.valid ? currentDifference : 0.0, !buyer, tr("average"));

    m_averageValue->setText(priceText(average));
    if (buyer) {
        showTrend(*m_averageTrendIcon, *m_averageTrend, averageDifference, false, tr("provider"));
    } else {
        m_averageTrendIcon->clear();
        m_averageTrend->setText(QStringLiteral("-"));
        UiHelpers::setRole(*m_averageTrend, QStringLiteral("trendNeutral"));
    }

    m_providerValue->setText(Formatting::number(m_averages.averageProviderPrice, 2));
    m_providerCard->setVisible(buyer);

    // Without a seller and a buyer there are no grid prices: explain why
    // instead of showing a meaningless "0 % below average".
    if (!m_validGrid) {
        m_currentTrendIcon->clear();
        m_currentTrend->clear();
        m_averageTrendIcon->clear();
        m_averageTrend->clear();
        m_hint->setText(m_gridHouseCount == 0
                            ? tr("Prices are calculated as soon as houses take part in the grid.")
                            : tr("Prices need at least one house with and one house without solar panels in "
                                 "the grid."));
    }
    m_hint->setVisible(!m_validGrid);
    m_currentTrendIcon->setVisible(m_validGrid);
    m_currentTrend->setVisible(m_validGrid);
    m_averageTrendIcon->setVisible(m_validGrid);
    m_averageTrend->setVisible(m_validGrid);
}

// Icon and text of a trend; sellers see inverted colours (a high price is good).
void PricePanel::showTrend(QLabel &icon, QLabel &text, double difference, bool reverseColors, const QString &target)
{
    const bool neutral = std::abs(difference) < 0.01;
    const bool above = difference > 0.0;
    QString role = QStringLiteral("trendNeutral");
    QString image;
    if (!neutral) {
        const bool trendUp = reverseColors ? !above : above;
        role = trendUp ? QStringLiteral("trendUp") : QStringLiteral("trendDown");
        if (reverseColors) {
            image = above ? QStringLiteral(":/images/above_green.png") : QStringLiteral(":/images/below_red.png");
        } else {
            image = trendUp ? QStringLiteral(":/images/above.png") : QStringLiteral(":/images/below.png");
        }
    }
    if (image.isEmpty()) {
        icon.clear();
        icon.setText(QStringLiteral("-"));
    } else {
        icon.setPixmap(UiHelpers::icon(image, Theme::px(16, m_scale), devicePixelRatioF()));
    }
    UiHelpers::setRole(icon, role);
    const QString percent = QString::number(std::lround(std::abs(difference)));
    text.setText(above ? tr("%1 % above %2").arg(percent, target) : tr("%1 % below %2").arg(percent, target));
    UiHelpers::setRole(text, role);
}

} // namespace NEnergy
