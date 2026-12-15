// SPDX-FileCopyrightText: 2026 Peter Altenbernd <peter.altenbernd@h-da.de>
// SPDX-License-Identifier: GPL-3.0-or-later

#include "DashboardWidget.h"

#include "Theme.h"

#include <QPainter>

namespace NEnergy {

namespace {

constexpr qint64 SeasonTransitionMs = 1800;

// Linear interpolation between two colours.
QColor blend(const QColor &from, const QColor &to, double progress)
{
    return QColor::fromRgbF(static_cast<float>(from.redF() + (to.redF() - from.redF()) * progress),
                            static_cast<float>(from.greenF() + (to.greenF() - from.greenF()) * progress),
                            static_cast<float>(from.blueF() + (to.blueF() - from.blueF()) * progress));
}

} // namespace

// Creates all panels, arranges them and forwards their signals.
DashboardWidget::DashboardWidget()
    : m_layout(std::make_unique<QVBoxLayout>())
    , m_middleLayout(std::make_unique<QHBoxLayout>())
    , m_leftLayout(std::make_unique<QVBoxLayout>())
    , m_rightLayout(std::make_unique<QVBoxLayout>())
    , m_header(std::make_unique<HeaderPanel>())
    , m_summary(std::make_unique<SummaryPanel>())
    , m_prices(std::make_unique<PricePanel>())
    , m_map(std::make_unique<NeighborhoodMap>())
    , m_info(std::make_unique<InfoSidebar>())
    , m_timeline(std::make_unique<TimelineBar>())
    , m_timer(std::make_unique<QTimer>())
{
    setObjectName(QStringLiteral("dashboard"));
    setLayout(m_layout.get());

    m_leftLayout->addWidget(m_summary.get());
    m_leftLayout->addWidget(m_prices.get());
    m_leftLayout->addStretch(1);
    m_rightLayout->addWidget(m_info.get());
    m_rightLayout->addStretch(1);
    m_middleLayout->addLayout(m_leftLayout.get());
    m_middleLayout->addWidget(m_map.get(), 1);
    m_middleLayout->addLayout(m_rightLayout.get());

    m_layout->addWidget(m_header.get());
    m_layout->addLayout(m_middleLayout.get(), 1);
    m_layout->addWidget(m_timeline.get());

    connect(m_map.get(), &NeighborhoodMap::houseClicked, this, &DashboardWidget::houseClicked);
    connect(m_header.get(), &HeaderPanel::optAllInClicked, this, &DashboardWidget::optAllInRequested);
    connect(m_header.get(), &HeaderPanel::optAllOutClicked, this, &DashboardWidget::optAllOutRequested);
    connect(m_header.get(), &HeaderPanel::settingsClicked, this, &DashboardWidget::settingsRequested);
    connect(m_header.get(), &HeaderPanel::infoClicked, this, &DashboardWidget::infoRequested);
    connect(m_header.get(), &HeaderPanel::seasonAnimationsToggled, this, &DashboardWidget::seasonAnimationsToggled);
    connect(m_header.get(), &HeaderPanel::energyAnimationsToggled, this, &DashboardWidget::energyAnimationsToggled);
    connect(m_timeline.get(), &TimelineBar::playToggled, this, &DashboardWidget::playToggled);
    connect(m_timeline.get(), &TimelineBar::dayRequested, this, &DashboardWidget::dayRequested);
    connect(m_timeline.get(), &TimelineBar::yearRequested, this, &DashboardWidget::yearRequested);

    m_timer->setInterval(40);
    connect(m_timer.get(), &QTimer::timeout, this, &DashboardWidget::animateBackground);
    m_clock.start();
    setScale(1.0);
}

// Re-styles the dashboard and lets every panel adapt its sizes.
void DashboardWidget::setScale(double scale)
{
    m_scale = scale;
    setStyleSheet(Theme::styleSheet(scale));
    const int margin = Theme::px(16, scale);
    m_layout->setContentsMargins(margin, Theme::px(12, scale), margin, Theme::px(12, scale));
    m_layout->setSpacing(Theme::px(14, scale));
    m_middleLayout->setSpacing(Theme::px(18, scale));
    m_leftLayout->setSpacing(Theme::px(14, scale));
    m_header->setScale(scale);
    m_summary->setScale(scale);
    m_prices->setScale(scale);
    m_map->setScale(scale);
    m_info->setScale(scale);
    m_timeline->setScale(scale);
    update();
}

// Stores the result and refreshes all panels.
void DashboardWidget::setResult(std::shared_ptr<const SimulationResult> result)
{
    m_result = std::move(result);
    m_map->setResult(m_result);
    refreshDay();
}

// Switches the day; starts a background transition if the season changes.
void DashboardWidget::setDay(int day)
{
    m_day = day;
    const Season season = seasonForDay(day);
    if (season != m_season) {
        m_previousSeason = m_season;
        m_season = season;
        m_transitionStart = m_clock.elapsed();
        updateTimer();
    }
    m_timeline->setDay(day);
    m_map->setDay(day);
    refreshDay();
}

// Forwards the year to the time line and the map.
void DashboardWidget::setYear(int year)
{
    m_timeline->setYear(year);
    m_map->setYear(year);
}

// Forwards the playback state to the time line.
void DashboardWidget::setPlaying(bool playing)
{
    m_timeline->setPlaying(playing);
}

// Enables the particle effects of the seasons.
void DashboardWidget::setSeasonAnimations(bool enabled)
{
    m_seasonAnimations = enabled;
    m_header->setSeasonAnimations(enabled);
    updateTimer();
    update();
}

// Enables the energy flow on the map.
void DashboardWidget::setEnergyAnimations(bool enabled)
{
    m_header->setEnergyAnimations(enabled);
    m_map->setEnergyAnimations(enabled);
}

// Background colour (cross-faded between seasons) and effects.
void DashboardWidget::paintEvent(QPaintEvent *event)
{
    Q_UNUSED(event)
    QPainter painter(this);
    const qint64 now = m_clock.elapsed();
    double progress = 1.0;
    if (m_transitionStart >= 0) {
        progress = std::min(1.0, static_cast<double>(now - m_transitionStart) / SeasonTransitionMs);
    }
    const QColor previous(Theme::seasonBackground(m_previousSeason));
    const QColor current(Theme::seasonBackground(m_season));
    painter.fillRect(rect(), blend(previous, current, progress));
    if (m_seasonAnimations) {
        const double seconds = static_cast<double>(now) / 1000.0;
        if (progress < 1.0) {
            m_effects.paint(painter, QRectF(rect()), m_previousSeason, seconds, 1.0 - progress, m_scale);
        }
        m_effects.paint(painter, QRectF(rect()), m_season, seconds, progress, m_scale);
    }
}

// Repaints and stops the timer when nothing moves any more.
void DashboardWidget::animateBackground()
{
    update();
    updateTimer();
}

// Fills all panels with the values of the current day.
void DashboardWidget::refreshDay()
{
    if (!m_result) {
        return;
    }
    const DayPanel panel = m_result->panel(m_day);
    m_header->setWeather(panel.avgTemp, panel.solarIrradiation, panel.valid);
    int gridHouseCount = 0;
    for (const House &house : m_result->houses()) {
        if (house.partOfGrid) {
            ++gridHouseCount;
        }
    }
    m_summary->setGridHouseCount(gridHouseCount);
    m_summary->setPanel(panel);
    m_prices->setGridState(gridHouseCount, m_result->validGrid());
    m_prices->setData(panel, m_result->averages());
    m_info->setAverages(m_result->averages());
}

// The timer runs while animations are on or a season transition is ongoing.
void DashboardWidget::updateTimer()
{
    const bool transitioning =
        m_transitionStart >= 0 && m_clock.elapsed() - m_transitionStart < SeasonTransitionMs;
    if (m_seasonAnimations || transitioning) {
        if (!m_timer->isActive()) {
            m_timer->start();
        }
    } else {
        m_timer->stop();
    }
}

} // namespace NEnergy
