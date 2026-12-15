// SPDX-FileCopyrightText: 2026 Peter Altenbernd <peter.altenbernd@h-da.de>
// SPDX-License-Identifier: GPL-3.0-or-later

#include "UiHelpers.h"

#include <QPainter>
#include <QStyle>
#include <QVariant>

namespace NEnergy {

// Label with dynamic property "role".
std::unique_ptr<QLabel> UiHelpers::label(const QString &role, const QString &text)
{
    std::unique_ptr<QLabel> result = std::make_unique<QLabel>(text);
    result->setProperty("role", role);
    return result;
}

// Frame with dynamic property "panel".
std::unique_ptr<QFrame> UiHelpers::panel()
{
    std::unique_ptr<QFrame> result = std::make_unique<QFrame>();
    result->setProperty("panel", true);
    result->setAttribute(Qt::WA_StyledBackground, true);
    return result;
}

// One pixel wide line styled by the "divider" role.
std::unique_ptr<QFrame> UiHelpers::divider(Qt::Orientation orientation)
{
    std::unique_ptr<QFrame> result = std::make_unique<QFrame>();
    result->setProperty("role", QStringLiteral("divider"));
    result->setAttribute(Qt::WA_StyledBackground, true);
    if (orientation == Qt::Horizontal) {
        result->setFixedHeight(1);
    } else {
        result->setFixedWidth(1);
    }
    return result;
}

// Tab look, checkable, pointing hand cursor, focus only via keyboard.
void UiHelpers::configureTab(QPushButton &button)
{
    button.setProperty("role", QStringLiteral("tab"));
    button.setCheckable(true);
    button.setCursor(Qt::PointingHandCursor);
    button.setFocusPolicy(Qt::TabFocus);
}

// Changes the role and forces the style to evaluate the selectors again.
void UiHelpers::setRole(QWidget &widget, const QString &role)
{
    if (widget.property("role").toString() == role) {
        return;
    }
    widget.setProperty("role", role);
    widget.style()->unpolish(&widget);
    widget.style()->polish(&widget);
    widget.update();
}

// High-DPI aware, smoothly scaled resource image.
QPixmap UiHelpers::icon(const QString &resource, int size, qreal devicePixelRatio)
{
    const int physical = qRound(size * devicePixelRatio);
    QPixmap pixmap = QPixmap(resource).scaled(physical, physical, Qt::KeepAspectRatio, Qt::SmoothTransformation);
    pixmap.setDevicePixelRatio(devicePixelRatio);
    return pixmap;
}

// Adds every PNG size of the icon to one QIcon.
QIcon UiHelpers::applicationIcon()
{
    QIcon icon;
    for (const int size : {16, 22, 24, 32, 48, 64, 128, 256, 512}) {
        icon.addFile(QStringLiteral(":/icons/nenergy-%1.png").arg(size), QSize(size, size));
    }
    return icon;
}

// Grey rectangle with a drop shadow, optionally with the solar panel image.
QPixmap UiHelpers::houseSymbol(const QColor &fill, bool withSolarPanel, int height, qreal devicePixelRatio)
{
    const int width = qRound(height * 74.0 / 64.0);
    QPixmap pixmap(qRound(width * devicePixelRatio), qRound(height * devicePixelRatio));
    pixmap.setDevicePixelRatio(devicePixelRatio);
    pixmap.fill(Qt::transparent);
    QPainter painter(&pixmap);
    painter.setRenderHint(QPainter::Antialiasing);
    painter.setRenderHint(QPainter::SmoothPixmapTransform);
    painter.scale(width / 74.0, height / 64.0);
    painter.setPen(Qt::NoPen);
    painter.setBrush(QColor(0, 0, 0, 46));
    painter.drawRoundedRect(QRectF(4, 4, 66, 56), 1, 1);
    painter.setBrush(fill);
    painter.drawRoundedRect(QRectF(0, 0, 66, 56), 1, 1);
    if (withSolarPanel) {
        painter.drawPixmap(QRectF(15.5, 10, 33, 33), QPixmap(QStringLiteral(":/images/solarpanel.png")), QRectF());
    }
    return pixmap;
}

// Thick light blue line with round caps.
QPixmap UiHelpers::powerLineSymbol(int height, qreal devicePixelRatio)
{
    const int width = qRound(height * 74.0 / 64.0);
    QPixmap pixmap(qRound(width * devicePixelRatio), qRound(height * devicePixelRatio));
    pixmap.setDevicePixelRatio(devicePixelRatio);
    pixmap.fill(Qt::transparent);
    QPainter painter(&pixmap);
    painter.setRenderHint(QPainter::Antialiasing);
    painter.scale(width / 74.0, height / 64.0);
    QPen pen(QColor(0x8b, 0xb6, 0xfd));
    pen.setWidthF(15.0);
    pen.setCapStyle(Qt::RoundCap);
    painter.setPen(pen);
    painter.drawLine(QPointF(8, 32), QPointF(62, 32));
    return pixmap;
}

} // namespace NEnergy
