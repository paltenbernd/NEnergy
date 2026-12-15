// SPDX-FileCopyrightText: 2026 Peter Altenbernd <peter.altenbernd@h-da.de>
// SPDX-License-Identifier: GPL-3.0-or-later

#include "Season.h"

namespace NEnergy {

// Same day ranges as getSeason() of the original frontend.
Season seasonForDay(int day)
{
    if (day <= 45 || day >= 330) {
        return Season::Winter;
    }
    if (day <= 131) {
        return Season::Spring;
    }
    if (day <= 249) {
        return Season::Summer;
    }
    return Season::Autumn;
}

// Returns the identifier of a season.
QString seasonId(Season season)
{
    switch (season) {
    case Season::Winter: return QStringLiteral("winter");
    case Season::Spring: return QStringLiteral("spring");
    case Season::Summer: return QStringLiteral("summer");
    case Season::Autumn: return QStringLiteral("autumn");
    }
    return QString();
}

} // namespace NEnergy
