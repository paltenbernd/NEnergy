// SPDX-FileCopyrightText: 2026 Peter Altenbernd <peter.altenbernd@h-da.de>
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ZoomableScrollArea.h"

#include <QNativeGestureEvent>
#include <QWheelEvent>

namespace NEnergy {

// No frame, the content follows the viewport size.
ZoomableScrollArea::ZoomableScrollArea()
{
    setFrameShape(QFrame::NoFrame);
    setWidgetResizable(true);
}

// One wheel notch (120 units) is one zoom step.
void ZoomableScrollArea::wheelEvent(QWheelEvent *event)
{
    if (!(event->modifiers() & Qt::ControlModifier)) {
        QScrollArea::wheelEvent(event);
        return;
    }
    m_wheelAccumulator += event->angleDelta().y();
    while (m_wheelAccumulator >= 120) {
        m_wheelAccumulator -= 120;
        Q_EMIT zoomInRequested();
    }
    while (m_wheelAccumulator <= -120) {
        m_wheelAccumulator += 120;
        Q_EMIT zoomOutRequested();
    }
    event->accept();
}

// Pinching by 10 % triggers one zoom step.
bool ZoomableScrollArea::viewportEvent(QEvent *event)
{
    if (event->type() == QEvent::NativeGesture) {
        const QNativeGestureEvent &gesture = static_cast<const QNativeGestureEvent &>(*event);
        if (gesture.gestureType() == Qt::ZoomNativeGesture) {
            m_pinchAccumulator += gesture.value();
            while (m_pinchAccumulator >= 0.1) {
                m_pinchAccumulator -= 0.1;
                Q_EMIT zoomInRequested();
            }
            while (m_pinchAccumulator <= -0.1) {
                m_pinchAccumulator += 0.1;
                Q_EMIT zoomOutRequested();
            }
            return true;
        }
        if (gesture.gestureType() == Qt::EndNativeGesture) {
            m_pinchAccumulator = 0.0;
        }
    }
    return QScrollArea::viewportEvent(event);
}

} // namespace NEnergy
