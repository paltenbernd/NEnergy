// SPDX-FileCopyrightText: 2026 Peter Altenbernd <peter.altenbernd@h-da.de>
// SPDX-License-Identifier: GPL-3.0-or-later

#include "SeasonEffects.h"

#include <QPainterPath>
#include <QRadialGradient>
#include <QRandomGenerator>

#include <array>
#include <cmath>

namespace NEnergy {

namespace {

// Uniform random number in [minimum, maximum).
double randomIn(QRandomGenerator &generator, double minimum, double maximum)
{
    return minimum + generator.generateDouble() * (maximum - minimum);
}

// Progress (0..1) of a looping animation with duration and delay.
double loopProgress(double seconds, double duration, double delay)
{
    const double value = std::fmod((seconds + delay) / duration, 1.0);
    return value < 0.0 ? value + 1.0 : value;
}

} // namespace

// Generates the particles once (same numbers as the original components).
SeasonEffects::SeasonEffects()
{
    QRandomGenerator generator(20260612u);
    for (int index = 0; index < 180; ++index) {
        Particle flake;
        flake.x = randomIn(generator, 0.0, 1.0);
        flake.duration = randomIn(generator, 5.0, 15.0);
        flake.delay = randomIn(generator, 0.0, 10.0);
        flake.opacity = randomIn(generator, 0.2, 1.0);
        flake.size = randomIn(generator, 2.0, 7.0);
        flake.drift = randomIn(generator, -20.0, 20.0);
        m_snow.push_back(flake);
    }
    const std::array<QColor, 4> petalColors = {QColor(0xf7, 0xb7, 0xd2), QColor(0xff, 0xd6, 0xe7),
                                               QColor(0xf4, 0xa7, 0xc8), QColor(0xff, 0xff, 0xff)};
    for (int index = 0; index < 55; ++index) {
        Particle petal;
        petal.x = randomIn(generator, 0.0, 1.0);
        petal.duration = randomIn(generator, 16.0, 30.0);
        petal.delay = randomIn(generator, 0.0, 14.0);
        petal.opacity = randomIn(generator, 0.25, 0.6);
        petal.size = randomIn(generator, 3.0, 6.0);
        petal.drift = randomIn(generator, -60.0, 60.0);
        petal.color = petalColors[static_cast<std::size_t>(generator.bounded(4))];
        m_petals.push_back(petal);
    }
    for (int index = 0; index < 32; ++index) {
        Particle drop;
        drop.x = randomIn(generator, 0.0, 1.0);
        drop.duration = randomIn(generator, 1.1, 2.0);
        drop.delay = randomIn(generator, 0.0, 2.5);
        drop.opacity = randomIn(generator, 0.22, 0.6);
        drop.size = randomIn(generator, 16.0, 28.0);
        m_rain.push_back(drop);
    }
    const std::array<QColor, 3> leafColors = {QColor(0xd9, 0x7b, 0x29), QColor(0xb4, 0x5a, 0x1e),
                                              QColor(0xe0, 0xa1, 0x3a)};
    for (int index = 0; index < 35; ++index) {
        Particle leaf;
        leaf.x = randomIn(generator, 0.0, 1.0);
        leaf.y = randomIn(generator, 0.4, 0.85);
        leaf.duration = randomIn(generator, 14.0, 32.0);
        leaf.delay = index * 0.6 + randomIn(generator, 0.0, 6.0);
        leaf.size = randomIn(generator, 4.0, 9.0);
        leaf.drift = randomIn(generator, -90.0, 90.0);
        leaf.opacity = 0.85;
        leaf.color = leafColors[static_cast<std::size_t>(generator.bounded(3))];
        m_leaves.push_back(leaf);
    }
}

// Dispatches to the effect of the season.
void SeasonEffects::paint(QPainter &painter, const QRectF &area, Season season, double seconds, double opacity,
                          double scale) const
{
    if (opacity <= 0.0) {
        return;
    }
    painter.save();
    painter.setRenderHint(QPainter::Antialiasing);
    painter.setClipRect(area);
    switch (season) {
    case Season::Winter: paintSnow(painter, area, seconds, opacity, scale); break;
    case Season::Spring: paintPetals(painter, area, seconds, opacity, scale); break;
    case Season::Summer: paintSun(painter, area, seconds, opacity); break;
    case Season::Autumn: paintAutumn(painter, area, seconds, opacity, scale); break;
    }
    painter.restore();
}

// White dots falling from top to bottom with a slight sideways sway.
void SeasonEffects::paintSnow(QPainter &painter, const QRectF &area, double seconds, double opacity,
                              double scale) const
{
    painter.setPen(Qt::NoPen);
    for (const Particle &flake : m_snow) {
        const double progress = loopProgress(seconds, flake.duration, flake.delay);
        const double x = area.left() + flake.x * area.width() + std::sin(progress * 6.283 * 2.0) * flake.drift * scale;
        const double y = area.top() - 10.0 + progress * (area.height() + 20.0);
        QColor color(255, 255, 255);
        color.setAlphaF(flake.opacity * opacity);
        painter.setBrush(color);
        const double radius = flake.size * scale / 2.0;
        painter.drawEllipse(QPointF(x, y), radius, radius);
    }
}

// Pink ellipses drifting slowly downwards while rotating.
void SeasonEffects::paintPetals(QPainter &painter, const QRectF &area, double seconds, double opacity,
                                double scale) const
{
    painter.setPen(Qt::NoPen);
    for (const Particle &petal : m_petals) {
        const double progress = loopProgress(seconds, petal.duration, petal.delay);
        const double x = area.left() + petal.x * area.width() + progress * petal.drift * scale;
        const double y = area.top() - 10.0 + progress * (area.height() + 20.0);
        QColor color = petal.color;
        color.setAlphaF(petal.opacity * opacity);
        painter.save();
        painter.translate(x, y);
        painter.rotate(progress * 540.0);
        painter.setBrush(color);
        painter.drawEllipse(QPointF(0, 0), petal.size * scale / 2.0, petal.size * scale * 0.72);
        painter.restore();
    }
}

// Warm radial glow and soft rays that slowly pulse.
void SeasonEffects::paintSun(QPainter &painter, const QRectF &area, double seconds, double opacity) const
{
    const double pulse = 0.5 + 0.5 * std::sin(seconds * 2.0 * M_PI / 4.0);
    const QPointF origin(area.right() - area.width() * 0.05, area.top() - area.height() * 0.05);
    const double radius = std::max(area.width(), area.height()) * 0.75;
    QRadialGradient glow(origin, radius);
    glow.setColorAt(0.0, QColor(255, 214, 102, static_cast<int>(110 * opacity * (0.75 + 0.25 * pulse))));
    glow.setColorAt(0.45, QColor(255, 226, 150, static_cast<int>(40 * opacity)));
    glow.setColorAt(1.0, QColor(255, 236, 180, 0));
    painter.setPen(Qt::NoPen);
    painter.setBrush(glow);
    painter.drawRect(area);

    painter.translate(origin);
    painter.rotate(std::fmod(seconds * 2.0, 360.0));
    for (int ray = 0; ray < 9; ++ray) {
        QPainterPath path;
        path.moveTo(0, 0);
        path.lineTo(radius, -radius * 0.035);
        path.lineTo(radius, radius * 0.035);
        path.closeSubpath();
        QColor color(255, 230, 160, static_cast<int>(26 * opacity * (0.6 + 0.4 * pulse)));
        painter.setBrush(color);
        painter.save();
        painter.rotate(90.0 + ray * 10.0);
        painter.drawPath(path);
        painter.restore();
    }
}

// Diagonal rain streaks and leaves that fall and settle on the ground.
void SeasonEffects::paintAutumn(QPainter &painter, const QRectF &area, double seconds, double opacity,
                                double scale) const
{
    for (const Particle &drop : m_rain) {
        const double progress = loopProgress(seconds, drop.duration, drop.delay);
        const double x = area.left() + drop.x * area.width() - progress * 30.0 * scale;
        const double y = area.top() - 30.0 + progress * (area.height() + 60.0);
        QColor color(150, 170, 200);
        color.setAlphaF(drop.opacity * opacity);
        painter.setPen(QPen(color, 1.2 * scale, Qt::SolidLine, Qt::RoundCap));
        painter.drawLine(QPointF(x, y), QPointF(x - 4.0 * scale, y + drop.size * scale));
    }
    painter.setPen(Qt::NoPen);
    for (const Particle &leaf : m_leaves) {
        const double progress = loopProgress(seconds, leaf.duration, leaf.delay);
        const double fall = std::min(1.0, progress / 0.7);
        const double fade = progress > 0.9 ? (1.0 - progress) / 0.1 : 1.0;
        const double x = area.left() + leaf.x * area.width() + leaf.drift * fall * scale
                         + std::sin(fall * 9.0) * 12.0 * scale * (1.0 - fall);
        const double y = area.top() - 10.0 + fall * (leaf.y * area.height() + 10.0);
        QColor color = leaf.color;
        color.setAlphaF(leaf.opacity * opacity * fade);
        painter.save();
        painter.translate(x, y);
        painter.rotate(fall * 300.0);
        painter.setBrush(color);
        painter.drawEllipse(QPointF(0, 0), leaf.size * scale, leaf.size * scale * 0.55);
        painter.restore();
    }
}

} // namespace NEnergy
