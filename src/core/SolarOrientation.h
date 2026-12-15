// SPDX-FileCopyrightText: 2026 Peter Altenbernd <peter.altenbernd@h-da.de>
// SPDX-License-Identifier: GPL-3.0-or-later

#pragma once

#include <QString>

#include <array>
#include <optional>

namespace NEnergy {

// Compass direction a roof (and its solar panels) faces; eight values.
enum class Orientation {
    North,
    NorthEast,
    East,
    SouthEast,
    South,
    SouthWest,
    West,
    NorthWest
};

// Yield of a solar system relative to the optimum (south, 30-40° tilt) in
// Germany, depending on orientation and roof tilt. The table follows the
// ranges published by German consumer and industry sources (flat roofs about
// 85-88 % in every direction; south-east/south-west 5-10 % less than south;
// east/west at 35° about 80-85 %; vertical surfaces about 30-70 %, lowest
// towards north). Values between the 10° steps are interpolated linearly.
class SolarOrientation
{
public:
    static constexpr double MinimumTilt = 0.0;
    static constexpr double MaximumTilt = 90.0;
    static constexpr double DefaultTilt = 30.0;
    static constexpr Orientation DefaultOrientation = Orientation::South;

    // Returns all eight orientations, clockwise from north.
    static const std::array<Orientation, 8> &all();

    // Returns the yield factor in percent (100 = optimum) for an orientation
    // and a roof tilt in degrees (clamped to 0..90).
    static double yieldFactorPercent(Orientation orientation, double tilt);

    // Returns the stable storage code ("N", "NE", "E", "SE", "S", "SW", "W", "NW").
    static QString code(Orientation orientation);

    // Converts a storage code back into an orientation (empty if unknown).
    static std::optional<Orientation> fromCode(const QString &code);

    // Returns the untranslated display name (context "Orientation").
    static QString sourceName(Orientation orientation);

    // Returns the translated display name (e.g. "Südost").
    static QString displayName(Orientation orientation);

    // Returns the azimuth deviation from south in degrees (0..180).
    static int deviationFromSouth(Orientation orientation);
};

} // namespace NEnergy
