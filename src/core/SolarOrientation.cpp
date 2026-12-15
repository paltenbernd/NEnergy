// SPDX-FileCopyrightText: 2026 Peter Altenbernd <peter.altenbernd@h-da.de>
// SPDX-License-Identifier: GPL-3.0-or-later

#include "SolarOrientation.h"

#include <QCoreApplication>

#include <cmath>

namespace NEnergy {

namespace {

// Yield factors in percent; rows: tilt 0°, 10°, ..., 90°; columns: deviation
// from south 0° (S), 45° (SE/SW), 90° (E/W), 135° (NE/NW), 180° (N).
constexpr std::array<std::array<double, 5>, 10> YieldTable = {{
    {{87.0, 87.0, 87.0, 87.0, 87.0}},  //  0°
    {{91.0, 89.0, 86.0, 81.0, 76.0}},  // 10°
    {{97.0, 94.0, 85.0, 75.0, 67.0}},  // 20°
    {{100.0, 96.0, 83.0, 69.0, 59.0}}, // 30°
    {{100.0, 95.0, 81.0, 63.0, 52.0}}, // 40°
    {{96.0, 92.0, 78.0, 57.0, 45.0}},  // 50°
    {{90.0, 87.0, 73.0, 51.0, 39.0}},  // 60°
    {{83.0, 80.0, 67.0, 45.0, 33.0}},  // 70°
    {{75.0, 72.0, 60.0, 39.0, 28.0}},  // 80°
    {{66.0, 64.0, 53.0, 34.0, 25.0}},  // 90°
}};

// Column of the table for an orientation (east and west are symmetric).
std::size_t columnFor(Orientation orientation)
{
    return static_cast<std::size_t>(SolarOrientation::deviationFromSouth(orientation) / 45);
}

} // namespace

// Clockwise list starting in the north.
const std::array<Orientation, 8> &SolarOrientation::all()
{
    static const std::array<Orientation, 8> orientations = {
        Orientation::North,     Orientation::NorthEast, Orientation::East, Orientation::SouthEast,
        Orientation::South,     Orientation::SouthWest, Orientation::West, Orientation::NorthWest};
    return orientations;
}

// Linear interpolation between the two neighbouring 10° rows.
double SolarOrientation::yieldFactorPercent(Orientation orientation, double tilt)
{
    if (std::isnan(tilt)) {
        tilt = DefaultTilt;
    }
    const double clamped = tilt < MinimumTilt ? MinimumTilt : (tilt > MaximumTilt ? MaximumTilt : tilt);
    const std::size_t column = columnFor(orientation);
    const std::size_t lower = static_cast<std::size_t>(std::floor(clamped / 10.0));
    if (lower >= YieldTable.size() - 1) {
        return YieldTable.back()[column];
    }
    const double fraction = (clamped - static_cast<double>(lower) * 10.0) / 10.0;
    const double from = YieldTable[lower][column];
    const double to = YieldTable[lower + 1][column];
    if (fraction == 0.0) {
        return from; // exact table value (e.g. exactly 100 % for south, 30°)
    }
    return from + (to - from) * fraction;
}

// Storage code of an orientation.
QString SolarOrientation::code(Orientation orientation)
{
    switch (orientation) {
    case Orientation::North: return QStringLiteral("N");
    case Orientation::NorthEast: return QStringLiteral("NE");
    case Orientation::East: return QStringLiteral("E");
    case Orientation::SouthEast: return QStringLiteral("SE");
    case Orientation::South: return QStringLiteral("S");
    case Orientation::SouthWest: return QStringLiteral("SW");
    case Orientation::West: return QStringLiteral("W");
    case Orientation::NorthWest: return QStringLiteral("NW");
    }
    return QStringLiteral("S");
}

// Case-insensitive lookup of a storage code.
std::optional<Orientation> SolarOrientation::fromCode(const QString &code)
{
    const QString normalized = code.trimmed().toUpper();
    for (const Orientation orientation : all()) {
        if (SolarOrientation::code(orientation) == normalized) {
            return orientation;
        }
    }
    return std::nullopt;
}

// English source names, marked for translation.
QString SolarOrientation::sourceName(Orientation orientation)
{
    switch (orientation) {
    case Orientation::North: return QStringLiteral(QT_TRANSLATE_NOOP("Orientation", "North"));
    case Orientation::NorthEast: return QStringLiteral(QT_TRANSLATE_NOOP("Orientation", "North-east"));
    case Orientation::East: return QStringLiteral(QT_TRANSLATE_NOOP("Orientation", "East"));
    case Orientation::SouthEast: return QStringLiteral(QT_TRANSLATE_NOOP("Orientation", "South-east"));
    case Orientation::South: return QStringLiteral(QT_TRANSLATE_NOOP("Orientation", "South"));
    case Orientation::SouthWest: return QStringLiteral(QT_TRANSLATE_NOOP("Orientation", "South-west"));
    case Orientation::West: return QStringLiteral(QT_TRANSLATE_NOOP("Orientation", "West"));
    case Orientation::NorthWest: return QStringLiteral(QT_TRANSLATE_NOOP("Orientation", "North-west"));
    }
    return QString();
}

// Translated name in the current UI language.
QString SolarOrientation::displayName(Orientation orientation)
{
    return QCoreApplication::translate("Orientation", sourceName(orientation).toUtf8().constData());
}

// 0 = south, 45 = south-east/-west, 90 = east/west, 135 = north-east/-west, 180 = north.
int SolarOrientation::deviationFromSouth(Orientation orientation)
{
    switch (orientation) {
    case Orientation::South: return 0;
    case Orientation::SouthEast:
    case Orientation::SouthWest: return 45;
    case Orientation::East:
    case Orientation::West: return 90;
    case Orientation::NorthEast:
    case Orientation::NorthWest: return 135;
    case Orientation::North: return 180;
    }
    return 0;
}

} // namespace NEnergy
