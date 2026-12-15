// SPDX-FileCopyrightText: 2026 Peter Altenbernd <peter.altenbernd@h-da.de>
// SPDX-License-Identifier: GPL-3.0-or-later

#pragma once

#include <QAbstractButton>

namespace NEnergy {

// A compact on/off switch like the animation toggles of the web frontend.
class ToggleSwitch : public QAbstractButton
{
    Q_OBJECT

public:
    // Creates an unchecked switch.
    ToggleSwitch();

    // Changes the size according to the zoom factor.
    void setScale(double scale);

    // Preferred size of the switch.
    QSize sizeHint() const override;

protected:
    // Draws track and thumb.
    void paintEvent(QPaintEvent *event) override;

private:
    double m_scale = 1.0;
};

} // namespace NEnergy
