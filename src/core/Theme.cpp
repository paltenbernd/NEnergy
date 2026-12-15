// SPDX-FileCopyrightText: 2026 Peter Altenbernd <peter.altenbernd@h-da.de>
// SPDX-License-Identifier: GPL-3.0-or-later

#include "Theme.h"

#include <QStringList>

#include <cmath>

namespace NEnergy {

// Rounds basePixels * scale, never returning less than one pixel.
int Theme::px(double basePixels, double scale)
{
    const long value = std::lround(basePixels * scale);
    return value < 1 ? 1 : static_cast<int>(value);
}

// Builds the style sheet. Widgets select their look with the dynamic
// properties "panel", "role" and "tabKind".
QString Theme::styleSheet(double scale)
{
    // Helper turning a base size into a "<n>px" string.
    struct Px {
        double scale;
        // Returns the scaled size with unit.
        QString operator()(double base) const
        {
            return QString::number(Theme::px(base, scale)) + QStringLiteral("px");
        }
    };
    const Px p{scale};
    const QString text = textFontFamilies();
    const QString numbers = numberFontFamilies();

    QStringList rules;
    rules << QStringLiteral("QWidget#dashboard { background: transparent; font-family: %1; }").arg(text)
          << QStringLiteral("QFrame[panel=\"true\"] { background-color: rgba(247, 243, 243, 238);"
                            " border-radius: %1; }").arg(p(10))
          << QStringLiteral("QLabel { color: #1d1c1c; font-size: %1; }").arg(p(14))
          << QStringLiteral("QLabel[role=\"headerTitle\"] { color: #3d3d3d; font-size: %1; font-weight: 800;"
                            " font-style: italic; }").arg(p(22))
          << QStringLiteral("QLabel[role=\"headerDescription\"] { color: rgba(0, 0, 0, 128); font-size: %1; }")
                 .arg(p(13))
          << QStringLiteral("QLabel[role=\"sectionLabel\"] { color: #787878; font-size: %1; font-weight: 700; }")
                 .arg(p(12))
          << QStringLiteral("QLabel[role=\"panelTitle\"] { color: #787878; font-size: %1; font-weight: 600; }")
                 .arg(p(16))
          << QStringLiteral("QLabel[role=\"gridSubtitle\"] { color: #9a9a9a; font-size: %1; font-weight: 600;"
                            " border-bottom: 1px dotted #b5b5b5; }").arg(p(11))
          << QStringLiteral("QLabel[role=\"itemLabel\"] { color: #5f5f5f; font-size: %1; }").arg(p(13))
          << QStringLiteral("QLabel[role=\"hint\"] { color: #8a5a00; background: rgba(255, 204, 0, 46);"
                            " border-radius: %1; padding: %2 %3; font-size: %4; }").arg(p(6), p(6), p(8), p(12))
          << QStringLiteral("QLabel[role=\"smallLabel\"] { color: #8a8a8a; font-size: %1; }").arg(p(11))
          << QStringLiteral("QLabel[role=\"unit\"] { color: #8a8a8a; font-size: %1; font-weight: 500; }").arg(p(12))
          << QStringLiteral("QLabel[role=\"valueGeneration\"] { color: #e0b400; font-size: %1; font-weight: 700;"
                            " font-family: %2; }").arg(p(21), numbers)
          << QStringLiteral("QLabel[role=\"valueConsumption\"] { color: #0084ff; font-size: %1; font-weight: 700;"
                            " font-family: %2; }").arg(p(21), numbers)
          << QStringLiteral("QLabel[role=\"valuePositive\"] { color: #16a34a; font-size: %1; font-weight: 700;"
                            " font-family: %2; }").arg(p(21), numbers)
          << QStringLiteral("QLabel[role=\"valueNegative\"] { color: #dc2626; font-size: %1; font-weight: 700;"
                            " font-family: %2; }").arg(p(21), numbers)
          << QStringLiteral("QLabel[role=\"valueNeutral\"] { color: #1d1c1c; font-size: %1; font-weight: 650;"
                            " font-family: %2; }").arg(p(17), numbers)
          << QStringLiteral("QLabel[role=\"valueMoney\"] { color: #3d9b5d; font-size: %1; font-weight: 700;"
                            " font-family: %2; }").arg(p(19), numbers)
          << QStringLiteral("QLabel[role=\"price\"] { color: #1d1c1c; font-size: %1; font-weight: 600;"
                            " font-family: %2; }").arg(p(26), numbers)
          << QStringLiteral("QLabel[role=\"priceAverage\"] { color: #878787; font-size: %1; font-weight: 600;"
                            " font-family: %2; }").arg(p(26), numbers)
          << QStringLiteral("QLabel[role=\"priceProvider\"] { color: #878787; font-size: %1; font-weight: 600;"
                            " font-family: %2; }").arg(p(19), numbers)
          << QStringLiteral("QLabel[role=\"trendUp\"] { color: #dc2626; font-size: %1; font-weight: 600; }").arg(p(12))
          << QStringLiteral("QLabel[role=\"trendDown\"] { color: #0fc351; font-size: %1; font-weight: 600; }").arg(p(12))
          << QStringLiteral("QLabel[role=\"trendNeutral\"] { color: #878787; font-size: %1; font-weight: 600; }")
                 .arg(p(12))
          << QStringLiteral("QLabel[role=\"iconGeneration\"] { background: rgba(255, 204, 0, 64); border-radius: %1; }")
                 .arg(p(7))
          << QStringLiteral("QLabel[role=\"iconConsumption\"] { background: rgba(0, 132, 255, 64); border-radius: %1; }")
                 .arg(p(7))
          << QStringLiteral("QLabel[role=\"iconEuro\"] { background: rgba(106, 106, 106, 64); border-radius: %1; }")
                 .arg(p(7))
          << QStringLiteral("QLabel[role=\"legendLabel\"] { color: #3d3d3d; font-size: %1; font-weight: 600; }").arg(p(13))
          << QStringLiteral("QFrame[role=\"divider\"] { background: #e3dcdc; border: none; }")
          << QStringLiteral("QWidget[role=\"tabBar\"] { background: #efe9e9; border-top-left-radius: %1;"
                            " border-top-right-radius: %1; }").arg(p(11))
          << QStringLiteral("QPushButton[role=\"tab\"] { background: transparent; color: #999999; border: none;"
                            " font-size: %1; font-weight: 600; padding: %2 %3; border-top-left-radius: %4;"
                            " border-top-right-radius: %4; }").arg(p(11), p(5), p(12), p(11))
          << QStringLiteral("QPushButton[role=\"tab\"]:hover { color: #4f4f4f; background: rgba(255, 255, 255, 128); }")
          << QStringLiteral("QPushButton[role=\"tab\"]:checked { color: #2f2f2f; font-weight: 800;"
                            " background: rgba(231, 239, 248, 230); }")
          << QStringLiteral("QPushButton[role=\"tab\"][tabKind=\"seller\"]:checked { background: rgba(255, 244, 225, 224); }")
          << QStringLiteral("QPushButton[role=\"action\"] { background: #f7f3f3; color: #3d3d3d;"
                            " border: 1px solid #e2dcdc; border-radius: %1; padding: %2 %3; font-size: %4;"
                            " font-weight: 600; }").arg(p(8), p(5), p(10), p(13))
          << QStringLiteral("QPushButton[role=\"action\"]:hover { background: #ffffff; }")
          << QStringLiteral("QPushButton[role=\"action\"]:pressed { background: #ebe5e5; }")
          << QStringLiteral("QPushButton[role=\"legendToggle\"] { background: transparent; border: none; color: #787878;"
                            " font-size: %1; font-weight: 600; text-align: left; padding: 0; }").arg(p(16))
          << QStringLiteral("QToolButton[role=\"round\"] { background: #f7f3f3; border: 1px solid #e2dcdc;"
                            " border-radius: %1; color: #3d3d3d; font-weight: 800; font-size: %2; }")
                 .arg(p(18), p(16))
          << QStringLiteral("QToolButton[role=\"round\"]:hover { background: #ffffff; }")
          << QStringLiteral("QToolButton[role=\"play\"] { background: transparent; border: none; }")
          << QStringLiteral("QSlider::groove:horizontal { height: %1; background: #e5dfdf; border-radius: %2; }")
                 .arg(p(8), p(4))
          << QStringLiteral("QSlider::sub-page:horizontal { background: #3b82f6; border-radius: %1; }").arg(p(4))
          << QStringLiteral("QSlider::handle:horizontal { background: #ffffff; border: %1 solid #3b82f6;"
                            " width: %2; height: %2; margin: %3 0; border-radius: %4; }")
                 .arg(p(2), p(14), QStringLiteral("-") + p(5), p(9))
          << QStringLiteral("QSpinBox { font-size: %1; font-weight: 700; padding: %2 %3; background: #f7f3f3;"
                            " border: 1px solid #e2dcdc; border-radius: %4; }").arg(p(14), p(3), p(6), p(6))
          << QStringLiteral("QDateEdit { font-size: %1; font-weight: 700; padding: %2 %3; background: #f7f3f3;"
                            " border: 1px solid #e2dcdc; border-radius: %4; }").arg(p(14), p(3), p(6), p(6));
    return rules.join(QLatin1Char('\n'));
}

// Light tints that resemble the seasonal backgrounds of the web frontend.
QString Theme::seasonBackground(Season season)
{
    switch (season) {
    case Season::Winter: return QStringLiteral("#edf2f8");
    case Season::Spring: return QStringLiteral("#fbf0f3");
    case Season::Summer: return QStringLiteral("#fdf5e2");
    case Season::Autumn: return QStringLiteral("#f5ece2");
    }
    return pageBackground();
}

// The body colour of the web frontend.
QString Theme::pageBackground()
{
    return QStringLiteral("#fcf6f1");
}

// Inter (as in the original) with common Linux fallbacks.
QString Theme::textFontFamilies()
{
    return QStringLiteral("\"Inter\", \"Noto Sans\", \"DejaVu Sans\", sans-serif");
}

// JetBrains Mono (as in the original) with common Linux fallbacks.
QString Theme::numberFontFamilies()
{
    return QStringLiteral("\"JetBrains Mono\", \"Hack\", \"DejaVu Sans Mono\", monospace");
}

} // namespace NEnergy
