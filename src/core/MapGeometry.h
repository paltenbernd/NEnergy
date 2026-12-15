// SPDX-FileCopyrightText: 2026 Peter Altenbernd <peter.altenbernd@h-da.de>
// SPDX-License-Identifier: GPL-3.0-or-later

#pragma once

#include <QPointF>
#include <QRectF>
#include <QString>

#include <optional>
#include <vector>

namespace NEnergy {

// Outline and placement of a house on the neighbourhood map (taken from the
// original frontend's houseShapes table).
struct HouseShape {
    QString id;
    std::vector<QPointF> points; // outline in local coordinates
    double rotation = 0.0;       // degrees, around the centre of the bounding box
    QPointF solarPosition;       // top left corner of the solar panel image
    QPointF positionPercent;     // top left corner in percent of the map size
    double width = 0.0;          // bounding box of the outline
    double height = 0.0;

    // Top left corner of the house in map coordinates.
    QPointF topLeft() const;

    // Centre of the house in map coordinates.
    QPointF center() const;
};

// A straight power line along a road.
struct LineSegment {
    QString id;
    QPointF from;
    QPointF to;
    bool roundCap = false;
};

// A rotated, rounded road rectangle in map coordinates.
struct RoadRect {
    QRectF rect;
    double radius = 0.0;
    double rotation = 0.0; // degrees
    QPointF origin;        // rotation origin
};

// Connection line between a house and the closest power line.
struct HouseConnection {
    QString houseId;
    QPointF from; // house centre
    QPointF to;   // point slightly inside the power line
    QString segmentId;
};

// Static geometry of the neighbourhood map in a 1266 x 976 coordinate space.
class MapGeometry
{
public:
    static constexpr double Width = 1266.0;
    static constexpr double Height = 976.0;

    // Returns all house shapes (23 houses).
    static const std::vector<HouseShape> &houses();

    // Returns the shape of a house or nothing if the id is unknown.
    static std::optional<HouseShape> house(const QString &id);

    // Returns the four power line segments along the roads.
    static const std::vector<LineSegment> &powerLines();

    // Returns the four road rectangles.
    static const std::vector<RoadRect> &roads();

    // Projects a point onto a line segment (clamped to its end points).
    static QPointF closestPointOnSegment(const QPointF &point, const QPointF &from, const QPointF &to);

    // Computes the connection of a house to the nearest power line; the end
    // point lies 12 units inside the line, as in the original frontend.
    static HouseConnection connectionFor(const HouseShape &shape);
};

} // namespace NEnergy
