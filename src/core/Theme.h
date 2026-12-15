// SPDX-FileCopyrightText: 2026 Peter Altenbernd <peter.altenbernd@h-da.de>
// SPDX-License-Identifier: GPL-3.0-or-later

#pragma once

#include "Season.h"

#include <QString>

namespace NEnergy {

// Colours and the zoom-dependent style sheet of the dashboard. The values
// are taken from the CSS of the original web frontend.
class Theme
{
public:
    // Scales a pixel size with the zoom factor (at least 1 px).
    static int px(double basePixels, double scale);

    // Returns the style sheet for the dashboard at the given zoom factor.
    static QString styleSheet(double scale);

    // Returns the page background colour of a season (#rrggbb).
    static QString seasonBackground(Season season);

    // Page background colour without season tint.
    static QString pageBackground();

    // Font families for normal text.
    static QString textFontFamilies();

    // Font families for numbers.
    static QString numberFontFamilies();
};

} // namespace NEnergy
