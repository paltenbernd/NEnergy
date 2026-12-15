// SPDX-FileCopyrightText: 2026 Peter Altenbernd <peter.altenbernd@h-da.de>
// SPDX-License-Identifier: GPL-3.0-or-later

#pragma once

#include "MapGeometry.h"
#include "SimulationResult.h"

#include <QElapsedTimer>
#include <QPixmap>
#include <QPolygonF>
#include <QTimer>
#include <QTransform>
#include <QWidget>

#include <memory>

namespace NEnergy {

// The interactive neighbourhood map: roads, power lines, houses (click to
// opt in/out), hover cards with the house statistics and the animated
// energy flow between sellers and buyers.
class NeighborhoodMap : public QWidget
{
    Q_OBJECT

public:
    // Creates the map widget.
    NeighborhoodMap();

    // Shows a new simulation result.
    void setResult(std::shared_ptr<const SimulationResult> result);

    // Shows the values of another day in the hover card.
    void setDay(int day);

    // Changes the simulated year shown in the hover card.
    void setYear(int year);

    // Enables or disables the energy flow animation.
    void setEnergyAnimations(bool enabled);

    // Adapts fonts of the hover card to the zoom factor.
    void setScale(double scale);

    // Preferred size (map aspect ratio 1266:976).
    QSize sizeHint() const override;

    // Smallest useful size.
    QSize minimumSizeHint() const override;

Q_SIGNALS:
    // A house was clicked (toggle grid participation).
    void houseClicked(const QString &houseId);

protected:
    // Paints the whole map.
    void paintEvent(QPaintEvent *event) override;

    // Tracks the hovered house.
    void mouseMoveEvent(QMouseEvent *event) override;

    // Emits houseClicked() for a left click on a house.
    void mousePressEvent(QMouseEvent *event) override;

    // Clears the hover state when the mouse leaves the map.
    void leaveEvent(QEvent *event) override;

private Q_SLOTS:
    // Advances the energy flow animation.
    void animate();

private:
    // Transformation from map coordinates (1266 x 976) to widget pixels.
    QTransform mapTransform() const;

    // Transformation from a house's local outline coordinates to map coordinates.
    QTransform houseTransform(const HouseShape &shape, bool hovered) const;

    // Returns the id of the house under a widget position (or an empty string).
    QString houseAt(const QPointF &position) const;

    // Returns the data of a house of the current result.
    House houseData(const QString &id) const;

    // True if the energy flow animation should currently run.
    bool energyFlowActive() const;

    // Starts or stops the animation timer.
    void updateTimer();

    // Draws the grey roads.
    void paintRoads(QPainter &painter) const;

    // Draws power lines and house connections.
    void paintPowerLines(QPainter &painter) const;

    // Draws a three-layered power line like the original "PowerLine".
    void paintLine(QPainter &painter, const QPointF &from, const QPointF &to, double width, bool roundCap) const;

    // Draws glowing roads and moving particles.
    void paintEnergyFlow(QPainter &painter, double seconds) const;

    // Draws all houses.
    void paintHouses(QPainter &painter) const;

    // Draws the hover card of the hovered house.
    void paintHoverCard(QPainter &painter) const;

    std::shared_ptr<const SimulationResult> m_result;
    int m_day = 1;
    int m_year = 2026;
    bool m_energyAnimations = false;
    double m_scale = 1.0;
    QString m_hovered;
    std::unique_ptr<QTimer> m_timer;
    QElapsedTimer m_clock;
    QPixmap m_solarPanel;
    QPixmap m_people;
    QPixmap m_heatPump;
    QPixmap m_electricVehicle;
};

} // namespace NEnergy
