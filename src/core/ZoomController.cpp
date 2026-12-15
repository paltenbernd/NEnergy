// SPDX-FileCopyrightText: 2026 Peter Altenbernd <peter.altenbernd@h-da.de>
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ZoomController.h"

#include <cmath>

namespace NEnergy {

// Stores the normalized initial factor.
ZoomController::ZoomController(double factor)
    : m_factor(normalize(factor))
{
}

// Returns the zoom factor.
double ZoomController::factor() const
{
    return m_factor;
}

// Returns the zoom factor in percent.
int ZoomController::percent() const
{
    return static_cast<int>(std::lround(m_factor * 100.0));
}

// Zooming in is possible below the maximum.
bool ZoomController::canZoomIn() const
{
    return m_factor < MaximumFactor - 1e-9;
}

// Zooming out is possible above the minimum.
bool ZoomController::canZoomOut() const
{
    return m_factor > MinimumFactor + 1e-9;
}

// Rounds to the 0.1 grid and clamps to the allowed range; NaN becomes 1.0.
double ZoomController::normalize(double factor)
{
    if (std::isnan(factor)) {
        return DefaultFactor;
    }
    const double rounded = std::round(factor / Step) * Step;
    if (rounded < MinimumFactor) {
        return MinimumFactor;
    }
    if (rounded > MaximumFactor) {
        return MaximumFactor;
    }
    return std::round(rounded * 10.0) / 10.0;
}

// Applies a new factor and emits factorChanged() on change.
void ZoomController::setFactor(double factor)
{
    const double normalized = normalize(factor);
    if (std::abs(normalized - m_factor) < 1e-9) {
        return;
    }
    m_factor = normalized;
    Q_EMIT factorChanged(m_factor);
}

// One step larger.
void ZoomController::zoomIn()
{
    setFactor(m_factor + Step);
}

// One step smaller.
void ZoomController::zoomOut()
{
    setFactor(m_factor - Step);
}

// Back to 100 %.
void ZoomController::reset()
{
    setFactor(DefaultFactor);
}

} // namespace NEnergy
