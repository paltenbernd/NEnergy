// SPDX-FileCopyrightText: 2026 Peter Altenbernd <peter.altenbernd@h-da.de>
// SPDX-License-Identifier: GPL-3.0-or-later

#pragma once

#include "HeaderPanel.h"
#include "InfoSidebar.h"
#include "NeighborhoodMap.h"
#include "PricePanel.h"
#include "Season.h"
#include "SeasonEffects.h"
#include "SimulationResult.h"
#include "SummaryPanel.h"
#include "TimelineBar.h"

#include <QElapsedTimer>
#include <QHBoxLayout>
#include <QTimer>
#include <QVBoxLayout>
#include <QWidget>

#include <memory>

namespace NEnergy {

// The main view: header, left sidebar (summary and prices), neighbourhood
// map, right sidebar (legend, yearly averages) and the time line, painted
// on a seasonal background. All sizes follow the zoom factor.
class DashboardWidget : public QWidget
{
    Q_OBJECT

public:
    // Builds the dashboard.
    DashboardWidget();

    // Applies a zoom factor (style sheet, icon sizes, minimum sizes).
    void setScale(double scale);

    // Shows a new simulation result.
    void setResult(std::shared_ptr<const SimulationResult> result);

    // Shows another day.
    void setDay(int day);

    // Shows the simulated year.
    void setYear(int year);

    // Updates the play/pause button.
    void setPlaying(bool playing);

    // Enables or disables the season animations.
    void setSeasonAnimations(bool enabled);

    // Enables or disables the energy flow animation.
    void setEnergyAnimations(bool enabled);

Q_SIGNALS:
    // A house on the map was clicked.
    void houseClicked(const QString &houseId);

    // "Opt all in" was requested.
    void optAllInRequested();

    // "Opt all out" was requested.
    void optAllOutRequested();

    // Play/pause was requested.
    void playToggled();

    // A day was chosen on the time line.
    void dayRequested(int day);

    // A year was entered on the time line.
    void yearRequested(int year);

    // The settings button was clicked.
    void settingsRequested();

    // The information button was clicked.
    void infoRequested();

    // The season switch was toggled.
    void seasonAnimationsToggled(bool enabled);

    // The energy switch was toggled.
    void energyAnimationsToggled(bool enabled);

protected:
    // Paints the seasonal background and its particle effects.
    void paintEvent(QPaintEvent *event) override;

private Q_SLOTS:
    // Repaints the background for the next animation frame.
    void animateBackground();

private:
    // Pushes the values of the current day into all panels.
    void refreshDay();

    // Starts or stops the background timer.
    void updateTimer();

    std::unique_ptr<QVBoxLayout> m_layout;
    std::unique_ptr<QHBoxLayout> m_middleLayout;
    std::unique_ptr<QVBoxLayout> m_leftLayout;
    std::unique_ptr<QVBoxLayout> m_rightLayout;
    std::unique_ptr<HeaderPanel> m_header;
    std::unique_ptr<SummaryPanel> m_summary;
    std::unique_ptr<PricePanel> m_prices;
    std::unique_ptr<NeighborhoodMap> m_map;
    std::unique_ptr<InfoSidebar> m_info;
    std::unique_ptr<TimelineBar> m_timeline;
    std::unique_ptr<QTimer> m_timer;
    SeasonEffects m_effects;
    QElapsedTimer m_clock;
    std::shared_ptr<const SimulationResult> m_result;
    int m_day = 1;
    double m_scale = 1.0;
    bool m_seasonAnimations = false;
    Season m_season = Season::Winter;
    Season m_previousSeason = Season::Winter;
    qint64 m_transitionStart = -1;
};

} // namespace NEnergy
