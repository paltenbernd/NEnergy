// SPDX-FileCopyrightText: 2026 Peter Altenbernd <peter.altenbernd@h-da.de>
// SPDX-License-Identifier: GPL-3.0-or-later

#pragma once

#include <QColor>
#include <QFrame>
#include <QIcon>
#include <QLabel>
#include <QPixmap>
#include <QPushButton>
#include <QString>

#include <memory>

namespace NEnergy {

// Small helpers to build the style-sheet driven dashboard widgets.
class UiHelpers
{
public:
    // Creates a label with the given style role and text.
    static std::unique_ptr<QLabel> label(const QString &role, const QString &text = QString());

    // Creates a rounded panel frame (style property panel=true).
    static std::unique_ptr<QFrame> panel();

    // Creates a thin horizontal or vertical divider line.
    static std::unique_ptr<QFrame> divider(Qt::Orientation orientation);

    // Turns a push button into a checkable tab of a tab bar.
    static void configureTab(QPushButton &button);

    // Assigns a style role and re-applies the style sheet.
    static void setRole(QWidget &widget, const QString &role);

    // Loads a resource image scaled to a square of size x size pixels while
    // respecting the device pixel ratio.
    static QPixmap icon(const QString &resource, int size, qreal devicePixelRatio);

    // Returns the application icon built from the PNG sizes in the resources
    // (works without the Qt SVG image format plugin).
    static QIcon applicationIcon();

    // Paints the small house symbol of the legend and the opt-in buttons.
    static QPixmap houseSymbol(const QColor &fill, bool withSolarPanel, int height, qreal devicePixelRatio);

    // Paints the power line symbol of the legend.
    static QPixmap powerLineSymbol(int height, qreal devicePixelRatio);
};

} // namespace NEnergy
