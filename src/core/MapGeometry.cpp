// SPDX-FileCopyrightText: 2026 Peter Altenbernd <peter.altenbernd@h-da.de>
// SPDX-License-Identifier: GPL-3.0-or-later

#include "MapGeometry.h"

#include <cmath>
#include <limits>

namespace NEnergy {

namespace {

// Creates a house shape and derives the bounding box of its outline.
HouseShape shape(const QString &id, std::vector<QPointF> points, double rotation, QPointF solarPosition,
                 QPointF positionPercent)
{
    HouseShape result;
    result.id = id;
    result.points = std::move(points);
    result.rotation = rotation;
    result.solarPosition = solarPosition;
    result.positionPercent = positionPercent;
    double minX = std::numeric_limits<double>::max();
    double minY = std::numeric_limits<double>::max();
    double maxX = std::numeric_limits<double>::lowest();
    double maxY = std::numeric_limits<double>::lowest();
    for (const QPointF &point : result.points) {
        minX = std::min(minX, point.x());
        minY = std::min(minY, point.y());
        maxX = std::max(maxX, point.x());
        maxY = std::max(maxY, point.y());
    }
    result.width = maxX - minX;
    result.height = maxY - minY;
    return result;
}

// Converts a rectangle of the original road SVG (view box 800 x 390, placed
// at 22 % of the map height and stretched to the full map width) into map
// coordinates.
RoadRect road(double x, double y, double width, double height, double radius, double rotation, double originX,
              double originY)
{
    const double scale = MapGeometry::Width / 800.0;
    const double offsetY = MapGeometry::Height * 0.22;
    RoadRect result;
    result.rect = QRectF(x * scale, offsetY + y * scale, width * scale, height * scale);
    result.radius = radius * scale;
    result.rotation = rotation;
    result.origin = QPointF(originX * scale, offsetY + originY * scale);
    return result;
}

} // namespace

// Converts the percentage position into map coordinates.
QPointF HouseShape::topLeft() const
{
    return QPointF(positionPercent.x() / 100.0 * MapGeometry::Width,
                   positionPercent.y() / 100.0 * MapGeometry::Height);
}

// Top left corner plus half the bounding box.
QPointF HouseShape::center() const
{
    return topLeft() + QPointF(width / 2.0, height / 2.0);
}

// The house table of the original frontend.
const std::vector<HouseShape> &MapGeometry::houses()
{
    static const std::vector<HouseShape> table = {
        shape(QStringLiteral("1"), {{0, 0}, {130, 0}, {130, 110}, {0, 110}}, 2, {38, 32}, {82, 85}),
        shape(QStringLiteral("3"), {{0, 0}, {133, 0}, {133, 110}, {0, 110}}, 8, {38, 32}, {69, 85}),
        shape(QStringLiteral("5"), {{0, 0}, {107, 0}, {104, 110}, {0, 110}}, 6, {25, 32}, {56, 85}),
        shape(QStringLiteral("7"), {{0, 0}, {95, 0}, {93, 141}, {0, 140}}, 8, {21, 48}, {46, 84}),
        shape(QStringLiteral("9"), {{0, 0}, {105, 0}, {106, 88}, {83, 88}, {82, 121}, {0, 120}}, 8, {27, 35}, {36, 85}),
        shape(QStringLiteral("11"), {{0, 0}, {172, 0}, {170, 128}, {0, 127}}, 7, {70, 40}, {19, 85}),
        shape(QStringLiteral("15"), {{0, 0}, {157, 0}, {157, 125}, {0, 125}}, 7, {50, 42}, {1, 82}),
        shape(QStringLiteral("20B"), {{0, 0}, {115, 0}, {115, 85}, {0, 85}}, 2, {35, 25}, {14, 62}),
        shape(QStringLiteral("20A"), {{0, 0}, {120, 0}, {120, 70}, {0, 70}}, 1, {38, 20}, {14, 54}),
        shape(QStringLiteral("20"), {{0, 0}, {125, 0}, {125, 130}, {0, 130}}, 2, {40, 50}, {14.5, 36.5}),
        shape(QStringLiteral("18"), {{0, 0}, {115, 0}, {115, 120}, {0, 120}}, 2, {40, 35}, {16, 19}),
        shape(QStringLiteral("16"), {{0, 0}, {100, 0}, {100, 100}, {0, 100}}, 2, {30, 30}, {38, 12}),
        shape(QStringLiteral("14"), {{0, 0}, {106, 0}, {106, 144}, {0, 144}}, -6, {30, 50}, {54, 5}),
        shape(QStringLiteral("10"), {{0, 0}, {129, 0}, {131, 125}, {0, 125}}, 2, {45, 45}, {69, 6}),
        shape(QStringLiteral("8"), {{0, 0}, {110, 0}, {110, 100}, {0, 100}}, 3, {28, 30}, {78, 29}),
        shape(QStringLiteral("6"), {{0, 0}, {122, 0}, {122, 90}, {0, 90}}, 4, {40, 30}, {76, 43}),
        shape(QStringLiteral("4"), {{0, 0}, {100, 0}, {100, 120}, {0, 120}}, 2, {23, 38}, {75, 57}),
        shape(QStringLiteral("2"), {{0, 0}, {115, 0}, {115, 125}, {0, 125}}, 3, {35, 40}, {86, 58}),
        shape(QStringLiteral("17"), {{0, 0}, {103, 0}, {103, 131}, {0, 131}}, 0, {30, 50}, {46, 58}),
        shape(QStringLiteral("19"), {{0, 0}, {108, 0}, {108, 155}, {0, 155}}, 2, {30, 60}, {58, 55}),
        shape(QStringLiteral("21"), {{0, 0}, {104, 0}, {104, 150}, {0, 150}}, 3, {35, 60}, {59, 32}),
        shape(QStringLiteral("25"), {{0, 0}, {120, 0}, {120, 120}, {0, 120}}, 4, {40, 40}, {33, 35}),
        shape(QStringLiteral("27"), {{0, 0}, {122, 0}, {122, 104}, {0, 104}}, 3, {40, 35}, {32, 54})
    };
    return table;
}

// Finds a house shape by id.
std::optional<HouseShape> MapGeometry::house(const QString &id)
{
    for (const HouseShape &entry : houses()) {
        if (entry.id == id) {
            return entry;
        }
    }
    return std::nullopt;
}

// The road segments carrying the power lines (roadSegments of the frontend).
const std::vector<LineSegment> &MapGeometry::powerLines()
{
    static const std::vector<LineSegment> table = {
        {QStringLiteral("left"), QPointF(359, 751), QPointF(377, 281), false},
        {QStringLiteral("right"), QPointF(889, 263), QPointF(897, 772), false},
        {QStringLiteral("bottom"), QPointF(1231, 801), QPointF(24, 751), true},
        {QStringLiteral("top"), QPointF(375, 268), QPointF(1124, 238), true},
    };
    return table;
}

// The four road rectangles of the frontend's road SVG.
const std::vector<RoadRect> &MapGeometry::roads()
{
    static const std::vector<RoadRect> table = {
        road(3, 324.167, 793.489, 28.6948, 14.3474, 2.31639, 1.15973, 273.167),
        road(222.055, 19.3645, 502.935, 30.8319, 15.4159, -2.2066, 222.055, 19.3645),
        road(162.701, 299.665, 331.793, 32.4859, 16.243, -87.9809, 212.701, 299.665),
        road(519.72, 315.212, 346.968, 34.0875, 17.0438, -90.8936, 559.72, 325.212),
    };
    return table;
}

// Orthogonal projection, clamped to the segment.
QPointF MapGeometry::closestPointOnSegment(const QPointF &point, const QPointF &from, const QPointF &to)
{
    const double dx = to.x() - from.x();
    const double dy = to.y() - from.y();
    const double lengthSquared = dx * dx + dy * dy;
    if (lengthSquared == 0.0) {
        return from;
    }
    double t = ((point.x() - from.x()) * dx + (point.y() - from.y()) * dy) / lengthSquared;
    t = std::max(0.0, std::min(1.0, t));
    return QPointF(from.x() + t * dx, from.y() + t * dy);
}

// Chooses the nearest power line and ends the connection 12 units inside it.
HouseConnection MapGeometry::connectionFor(const HouseShape &shape)
{
    const QPointF center = shape.center();
    HouseConnection connection;
    connection.houseId = shape.id;
    connection.from = center;
    double bestDistance = std::numeric_limits<double>::max();
    QPointF bestPoint = center;
    for (const LineSegment &segment : powerLines()) {
        const QPointF candidate = closestPointOnSegment(center, segment.from, segment.to);
        const double distance = std::hypot(candidate.x() - center.x(), candidate.y() - center.y());
        if (distance < bestDistance) {
            bestDistance = distance;
            bestPoint = candidate;
            connection.segmentId = segment.id;
        }
    }
    const double dx = center.x() - bestPoint.x();
    const double dy = center.y() - bestPoint.y();
    const double length = std::hypot(dx, dy);
    if (length > 0.0) {
        connection.to = QPointF(bestPoint.x() + dx / length * 12.0, bestPoint.y() + dy / length * 12.0);
    } else {
        connection.to = bestPoint;
    }
    return connection;
}

} // namespace NEnergy
