// SPDX-FileCopyrightText: 2026 Peter Altenbernd <peter.altenbernd@h-da.de>
// SPDX-License-Identifier: GPL-3.0-or-later

#pragma once

#include <QString>

namespace NEnergy {

// The four seasons used for the background and its animations.
enum class Season {
    Winter,
    Spring,
    Summer,
    Autumn
};

// Maps a day of year to a season with the boundaries of the original
// frontend: winter <= 45 or >= 330, spring 46..131, summer 132..249,
// autumn 250..329.
Season seasonForDay(int day);

// Returns a stable, untranslated identifier ("winter", "spring", ...).
QString seasonId(Season season);

} // namespace NEnergy
