// SPDX-FileCopyrightText: 2026 Peter Altenbernd <peter.altenbernd@h-da.de>
// SPDX-License-Identifier: GPL-3.0-or-later

#pragma once

#include <QScrollArea>

namespace NEnergy {

// Scroll area that turns Ctrl + mouse wheel and touchpad pinch gestures
// into zoom requests; without Ctrl the wheel scrolls as usual.
class ZoomableScrollArea : public QScrollArea
{
    Q_OBJECT

public:
    // Creates a borderless, resizable scroll area.
    ZoomableScrollArea();

Q_SIGNALS:
    // The user wants to enlarge the view.
    void zoomInRequested();

    // The user wants to shrink the view.
    void zoomOutRequested();

protected:
    // Ctrl + wheel zooms, everything else scrolls.
    void wheelEvent(QWheelEvent *event) override;

    // Handles native pinch gestures of touchpads.
    bool viewportEvent(QEvent *event) override;

private:
    int m_wheelAccumulator = 0;
    double m_pinchAccumulator = 0.0;
};

} // namespace NEnergy
