// SPDX-FileCopyrightText: 2026 Peter Altenbernd <peter.altenbernd@h-da.de>
// SPDX-License-Identifier: GPL-3.0-or-later

#pragma once

#include "Season.h"

#include <QColor>
#include <QPainter>
#include <QRectF>

#include <vector>

namespace NEnergy {

// Particle effects of the seasons (snow, blossoms, sun rays, rain and
// leaves), inspired by the CSS animations of the web frontend.
class SeasonEffects
{
public:
    // Creates the particle sets with a fixed random seed.
    SeasonEffects();

    // Paints the effect of a season into the area. seconds is the running
    // animation time, opacity fades the effect in and out.
    void paint(QPainter &painter, const QRectF &area, Season season, double seconds, double opacity,
               double scale) const;

private:
    // Properties of one particle; positions are relative (0..1).
    struct Particle {
        double x = 0.0;
        double y = 0.0;
        double duration = 1.0;
        double delay = 0.0;
        double size = 1.0;
        double opacity = 1.0;
        double drift = 0.0;
        QColor color;
    };

    // Falling snow flakes.
    void paintSnow(QPainter &painter, const QRectF &area, double seconds, double opacity, double scale) const;

    // Falling blossom petals.
    void paintPetals(QPainter &painter, const QRectF &area, double seconds, double opacity, double scale) const;

    // Pulsing sun rays from the upper right corner.
    void paintSun(QPainter &painter, const QRectF &area, double seconds, double opacity) const;

    // Rain drops and tumbling leaves.
    void paintAutumn(QPainter &painter, const QRectF &area, double seconds, double opacity, double scale) const;

    std::vector<Particle> m_snow;
    std::vector<Particle> m_petals;
    std::vector<Particle> m_rain;
    std::vector<Particle> m_leaves;
};

} // namespace NEnergy
