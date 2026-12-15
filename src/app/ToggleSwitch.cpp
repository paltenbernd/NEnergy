// SPDX-FileCopyrightText: 2026 Peter Altenbernd <peter.altenbernd@h-da.de>
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ToggleSwitch.h"

#include <QPainter>

namespace NEnergy {

// Checkable button with a pointing hand cursor.
ToggleSwitch::ToggleSwitch()
{
    setCheckable(true);
    setCursor(Qt::PointingHandCursor);
    setFocusPolicy(Qt::TabFocus);
}

// Stores the zoom factor and recomputes the geometry.
void ToggleSwitch::setScale(double scale)
{
    m_scale = scale;
    updateGeometry();
    update();
}

// 34 x 18 px at 100 %.
QSize ToggleSwitch::sizeHint() const
{
    return QSize(qRound(34 * m_scale), qRound(18 * m_scale));
}

// Grey track when off, blue when on; white thumb with a shadow.
void ToggleSwitch::paintEvent(QPaintEvent *event)
{
    Q_UNUSED(event)
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);
    const QRectF track = QRectF(rect()).adjusted(1, 1, -1, -1);
    const qreal radius = track.height() / 2.0;
    painter.setPen(Qt::NoPen);
    QColor trackColor = isChecked() ? QColor(0x3b, 0x82, 0xf6) : QColor(0xcf, 0xc9, 0xc9);
    if (!isEnabled()) {
        trackColor.setAlpha(110);
    }
    painter.setBrush(trackColor);
    painter.drawRoundedRect(track, radius, radius);

    const qreal margin = 2.0 * m_scale;
    const qreal diameter = track.height() - 2.0 * margin;
    const qreal x = isChecked() ? track.right() - margin - diameter : track.left() + margin;
    const QRectF thumb(x, track.top() + margin, diameter, diameter);
    painter.setBrush(QColor(0, 0, 0, 40));
    painter.drawEllipse(thumb.translated(0, 1));
    painter.setBrush(Qt::white);
    painter.drawEllipse(thumb);
    if (hasFocus()) {
        painter.setBrush(Qt::NoBrush);
        painter.setPen(QPen(QColor(0x3b, 0x82, 0xf6, 120), 1.5));
        painter.drawRoundedRect(track.adjusted(-0.5, -0.5, 0.5, 0.5), radius, radius);
    }
}

} // namespace NEnergy
