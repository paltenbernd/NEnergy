// SPDX-FileCopyrightText: 2026 Peter Altenbernd <peter.altenbernd@h-da.de>
// SPDX-License-Identifier: GPL-3.0-or-later

#pragma once

#include <QObject>

namespace NEnergy {

// Holds the zoom factor of the dashboard view and implements zoom in, zoom
// out and reset in fixed steps between 50 % and 200 %.
class ZoomController : public QObject
{
    Q_OBJECT

public:
    static constexpr double MinimumFactor = 0.5;
    static constexpr double MaximumFactor = 2.0;
    static constexpr double Step = 0.1;
    static constexpr double DefaultFactor = 1.0;

    // Creates a controller with the given initial factor (clamped).
    explicit ZoomController(double factor = DefaultFactor);

    // Returns the zoom factor (1.0 = 100 %).
    double factor() const;

    // Returns the zoom factor in percent, rounded.
    int percent() const;

    // Returns true if zooming in is still possible.
    bool canZoomIn() const;

    // Returns true if zooming out is still possible.
    bool canZoomOut() const;

    // Clamps and rounds a factor to the allowed range and step grid.
    static double normalize(double factor);

public Q_SLOTS:
    // Sets the zoom factor (clamped to 0.5..2.0, rounded to 0.1).
    void setFactor(double factor);

    // Enlarges the view by one step.
    void zoomIn();

    // Shrinks the view by one step.
    void zoomOut();

    // Restores 100 %.
    void reset();

Q_SIGNALS:
    // Emitted when the zoom factor changes.
    void factorChanged(double factor);

private:
    double m_factor = DefaultFactor;
};

} // namespace NEnergy
