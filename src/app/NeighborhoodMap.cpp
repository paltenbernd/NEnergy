// SPDX-FileCopyrightText: 2026 Peter Altenbernd <peter.altenbernd@h-da.de>
// SPDX-License-Identifier: GPL-3.0-or-later

#include "NeighborhoodMap.h"

#include "EnergyCalculator.h"
#include "Formatting.h"
#include "SolarOrientation.h"
#include "Theme.h"

#include <QFontMetricsF>
#include <QMouseEvent>
#include <QPainter>
#include <QPainterPath>

#include <cmath>
#include <vector>

namespace NEnergy {

namespace {

constexpr double ParticleCycleSeconds = 2.6;
const std::array<double, 6> ParticleOffsets = {0.0, 0.16, 0.32, 0.48, 0.64, 0.8};

// Smooth ease-in-out curve approximating the SVG key spline 0.42 0 0.58 1.
double easeInOut(double t)
{
    return t * t * (3.0 - 2.0 * t);
}

// Opacity ramp of a particle (keyTimes 0;0.15;0.85;1 -> 0;0.95;0.95;0).
double particleOpacity(double t)
{
    if (t < 0.15) {
        return 0.95 * t / 0.15;
    }
    if (t > 0.85) {
        return 0.95 * (1.0 - t) / 0.15;
    }
    return 0.95;
}

// Builds a font with the dashboard font families at a pixel size.
QFont pixelFont(int pixels, int weight, bool monospace)
{
    QFont font;
    if (monospace) {
        font.setFamilies({QStringLiteral("JetBrains Mono"), QStringLiteral("Hack"), QStringLiteral("DejaVu Sans Mono")});
        font.setStyleHint(QFont::Monospace);
    } else {
        font.setFamilies({QStringLiteral("Inter"), QStringLiteral("Noto Sans"), QStringLiteral("DejaVu Sans")});
    }
    font.setPixelSize(pixels < 1 ? 1 : pixels);
    font.setWeight(static_cast<QFont::Weight>(weight));
    return font;
}

// One line of the hover card.
struct CardRow {
    QString label;
    QString value;
    QString unit;
    QColor color;
};

} // namespace

// Loads the images used for painting and enables mouse tracking.
NeighborhoodMap::NeighborhoodMap()
    : m_timer(std::make_unique<QTimer>())
    , m_solarPanel(QStringLiteral(":/images/solarpanel.png"))
    , m_people(QStringLiteral(":/images/people.png"))
    , m_heatPump(QStringLiteral(":/images/heatPump.png"))
    , m_electricVehicle(QStringLiteral(":/images/eVehicle.png"))
{
    setMouseTracking(true);
    setAttribute(Qt::WA_OpaquePaintEvent, false);
    setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    setToolTip(QString());
    setAccessibleName(tr("Neighborhood map"));
    setAccessibleDescription(tr("Click on houses to add them to or remove them from the grid."));
    m_timer->setInterval(33);
    connect(m_timer.get(), &QTimer::timeout, this, &NeighborhoodMap::animate);
    m_clock.start();
}

// Replaces the result and repaints.
void NeighborhoodMap::setResult(std::shared_ptr<const SimulationResult> result)
{
    m_result = std::move(result);
    updateTimer();
    update();
}

// Changes the day shown in the hover card.
void NeighborhoodMap::setDay(int day)
{
    m_day = day;
    if (!m_hovered.isEmpty()) {
        update();
    }
}

// Changes the year shown in the hover card.
void NeighborhoodMap::setYear(int year)
{
    m_year = year;
    if (!m_hovered.isEmpty()) {
        update();
    }
}

// Switches the energy flow animation.
void NeighborhoodMap::setEnergyAnimations(bool enabled)
{
    m_energyAnimations = enabled;
    updateTimer();
    update();
}

// Stores the zoom factor for the hover card.
void NeighborhoodMap::setScale(double scale)
{
    m_scale = scale;
    updateGeometry();
    update();
}

// Roughly 760 x 586 px at 100 %.
QSize NeighborhoodMap::sizeHint() const
{
    return QSize(Theme::px(760, m_scale), Theme::px(586, m_scale));
}

// Roughly 430 x 330 px at 100 %.
QSize NeighborhoodMap::minimumSizeHint() const
{
    return QSize(Theme::px(430, m_scale), Theme::px(332, m_scale));
}

// Paints roads, lines, energy flow, houses and the hover card in this order.
void NeighborhoodMap::paintEvent(QPaintEvent *event)
{
    Q_UNUSED(event)
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);
    painter.setRenderHint(QPainter::SmoothPixmapTransform);
    painter.setTransform(mapTransform());
    paintRoads(painter);
    paintPowerLines(painter);
    if (energyFlowActive()) {
        paintEnergyFlow(painter, static_cast<double>(m_clock.elapsed()) / 1000.0);
    }
    paintHouses(painter);
    painter.resetTransform();
    paintHoverCard(painter);
}

// Updates the hovered house and the cursor.
void NeighborhoodMap::mouseMoveEvent(QMouseEvent *event)
{
    const QString house = houseAt(event->position());
    if (house != m_hovered) {
        m_hovered = house;
        setCursor(house.isEmpty() ? Qt::ArrowCursor : Qt::PointingHandCursor);
        update();
    }
    QWidget::mouseMoveEvent(event);
}

// A left click on a house toggles its grid participation.
void NeighborhoodMap::mousePressEvent(QMouseEvent *event)
{
    if (event->button() == Qt::LeftButton) {
        const QString house = houseAt(event->position());
        if (!house.isEmpty()) {
            Q_EMIT houseClicked(house);
            event->accept();
            return;
        }
    }
    QWidget::mousePressEvent(event);
}

// Removes the hover card.
void NeighborhoodMap::leaveEvent(QEvent *event)
{
    if (!m_hovered.isEmpty()) {
        m_hovered.clear();
        unsetCursor();
        update();
    }
    QWidget::leaveEvent(event);
}

// Repaints for the next animation frame.
void NeighborhoodMap::animate()
{
    update();
}

// Fits the map into the widget while keeping the aspect ratio.
QTransform NeighborhoodMap::mapTransform() const
{
    const double scale = std::min(width() / MapGeometry::Width, height() / MapGeometry::Height);
    const double offsetX = (width() - MapGeometry::Width * scale) / 2.0;
    const double offsetY = (height() - MapGeometry::Height * scale) / 2.0;
    QTransform transform;
    transform.translate(offsetX, offsetY);
    transform.scale(scale, scale);
    return transform;
}

// Position, rotation around the centre and the hover enlargement (1.02).
QTransform NeighborhoodMap::houseTransform(const HouseShape &shape, bool hovered) const
{
    const QPointF topLeft = shape.topLeft();
    const double centerX = (shape.width + 4.0) / 2.0;
    const double centerY = (shape.height + 4.0) / 2.0;
    QTransform transform;
    transform.translate(topLeft.x(), topLeft.y());
    transform.translate(centerX, centerY);
    transform.rotate(shape.rotation);
    if (hovered) {
        transform.scale(1.02, 1.02);
    }
    transform.translate(-centerX, -centerY);
    return transform;
}

// Hit test against the rotated outlines (last painted house wins).
QString NeighborhoodMap::houseAt(const QPointF &position) const
{
    const QTransform map = mapTransform();
    const std::vector<HouseShape> &shapes = MapGeometry::houses();
    for (auto it = shapes.rbegin(); it != shapes.rend(); ++it) {
        QPolygonF outline;
        for (const QPointF &point : it->points) {
            outline << point;
        }
        const QPolygonF mapped = (houseTransform(*it, it->id == m_hovered) * map).map(outline);
        if (mapped.containsPoint(position, Qt::OddEvenFill)) {
            return it->id;
        }
    }
    return QString();
}

// Looks up the house in the current result.
House NeighborhoodMap::houseData(const QString &id) const
{
    if (m_result) {
        const int index = indexOfHouse(m_result->houses(), id);
        if (index >= 0) {
            return m_result->houses()[static_cast<std::size_t>(index)];
        }
    }
    House house;
    house.id = id;
    return house;
}

// Animation only with the switch on and a grid with sellers and buyers.
bool NeighborhoodMap::energyFlowActive() const
{
    return m_energyAnimations && m_result && m_result->validGrid();
}

// Runs the timer only while the animation is visible.
void NeighborhoodMap::updateTimer()
{
    if (energyFlowActive()) {
        if (!m_timer->isActive()) {
            m_timer->start();
        }
    } else {
        m_timer->stop();
    }
}

// Rounded, rotated rectangles in light grey with a subtle inner shadow.
void NeighborhoodMap::paintRoads(QPainter &painter) const
{
    painter.save();
    painter.setPen(Qt::NoPen);
    for (const RoadRect &road : MapGeometry::roads()) {
        painter.save();
        painter.translate(road.origin);
        painter.rotate(road.rotation);
        painter.translate(-road.origin);
        painter.setBrush(QColor(0xc9, 0xc9, 0xc9));
        painter.drawRoundedRect(road.rect, road.radius, road.radius);
        painter.setBrush(QColor(0xd4, 0xd4, 0xd4));
        painter.drawRoundedRect(road.rect.adjusted(3, 4, 0, 0), road.radius, road.radius);
        painter.restore();
    }
    painter.restore();
}

// Road power lines (width 16) and the connections of grid houses (width 10).
void NeighborhoodMap::paintPowerLines(QPainter &painter) const
{
    for (const LineSegment &segment : MapGeometry::powerLines()) {
        paintLine(painter, segment.from, segment.to, 16.0, segment.roundCap);
    }
    if (!m_result) {
        return;
    }
    for (const House &house : m_result->houses()) {
        if (!house.partOfGrid) {
            continue;
        }
        const std::optional<HouseShape> shape = MapGeometry::house(house.id);
        if (!shape) {
            continue;
        }
        const HouseConnection connection = MapGeometry::connectionFor(*shape);
        paintLine(painter, connection.from, connection.to, 10.0, false);
    }
}

// Darker base line, brighter inner line and a faint offset shadow.
void NeighborhoodMap::paintLine(QPainter &painter, const QPointF &from, const QPointF &to, double width,
                                bool roundCap) const
{
    const Qt::PenCapStyle cap = roundCap ? Qt::RoundCap : Qt::SquareCap;
    QColor darker(0x3b, 0x82, 0xf6);
    darker.setAlphaF(0.5);
    QColor brighter(0x93, 0xc5, 0xfd);
    brighter.setAlphaF(0.7);
    QColor shadow(0x1d, 0x4e, 0xd8);
    shadow.setAlphaF(0.1);
    painter.setPen(QPen(darker, width, Qt::SolidLine, cap));
    painter.drawLine(from, to);
    painter.setPen(QPen(brighter, width - 2.0, Qt::SolidLine, cap));
    painter.drawLine(from, to);
    painter.setPen(QPen(shadow, width - 2.0, Qt::SolidLine, cap));
    painter.drawLine(from + QPointF(1, 1), to + QPointF(1, 1));
}

// Breathing glow and moving highlights on the roads, particles on the
// connections (sellers push energy to the line, buyers pull it).
void NeighborhoodMap::paintEnergyFlow(QPainter &painter, double seconds) const
{
    painter.save();
    const double breathe = 0.5 + 0.5 * std::sin(seconds * 2.0 * M_PI / 3.6);
    for (const LineSegment &segment : MapGeometry::powerLines()) {
        QColor glow(0xb8, 0xd3, 0xfb);
        glow.setAlphaF(0.25 + 0.2 * breathe);
        painter.setPen(QPen(glow, 10.0, Qt::SolidLine, Qt::RoundCap));
        painter.drawLine(segment.from, segment.to);

        QPen core(QColor(0xb8, 0xd3, 0xfb, 90), 2.0, Qt::CustomDashLine, Qt::RoundCap);
        core.setDashPattern({14.0, 9.0});
        core.setDashOffset(-std::fmod(seconds / 1.1, 1.0) * 23.0);
        painter.setPen(core);
        painter.drawLine(segment.from, segment.to);

        QPen highlight(QColor(255, 255, 255, 110), 3.2, Qt::CustomDashLine, Qt::RoundCap);
        highlight.setDashPattern({4.4, 16.9});
        highlight.setDashOffset(-std::fmod(seconds / 1.4, 1.0) * 21.3);
        painter.setPen(highlight);
        painter.drawLine(segment.from, segment.to);
    }

    painter.setPen(Qt::NoPen);
    for (const House &house : m_result->houses()) {
        if (!house.partOfGrid) {
            continue;
        }
        const std::optional<HouseShape> shape = MapGeometry::house(house.id);
        if (!shape) {
            continue;
        }
        const HouseConnection connection = MapGeometry::connectionFor(*shape);
        const QPointF start = house.hasSolar ? connection.from : connection.to;
        const QPointF end = house.hasSolar ? connection.to : connection.from;
        for (std::size_t index = 0; index < ParticleOffsets.size(); ++index) {
            const double phase = std::fmod(seconds / ParticleCycleSeconds + ParticleOffsets[index], 1.0);
            const double progress = easeInOut(phase);
            const QPointF position = start + (end - start) * progress;
            const double radius = index % 2 == 0 ? 3.2 : 2.4;
            const double opacity = particleOpacity(phase);
            QColor halo(0xdb, 0xe9, 0xff);
            halo.setAlphaF(opacity * 0.35);
            painter.setBrush(halo);
            painter.drawEllipse(position, radius * 2.4, radius * 2.4);
            QColor particle(0xdb, 0xe9, 0xff);
            particle.setAlphaF(opacity);
            painter.setBrush(particle);
            painter.drawEllipse(position, radius, radius);
        }
    }
    painter.restore();
}

// Shadow, outline (dark when opted in), solar panel and the hover number.
void NeighborhoodMap::paintHouses(QPainter &painter) const
{
    const QTransform map = painter.transform();
    const QFont numberFont = pixelFont(23, QFont::DemiBold, false);
    for (const HouseShape &shape : MapGeometry::houses()) {
        if (shape.id == m_hovered) {
            continue; // painted last, on top of its neighbours
        }
        const House house = houseData(shape.id);
        painter.setTransform(houseTransform(shape, false) * map);
        QPolygonF outline;
        for (const QPointF &point : shape.points) {
            outline << point;
        }
        painter.setPen(Qt::NoPen);
        painter.setBrush(QColor(0, 0, 0, 64));
        painter.drawPolygon(outline.translated(5, 7));
        painter.setBrush(house.partOfGrid ? QColor(0x82, 0x82, 0x82) : QColor(0xd9, 0xd9, 0xd9));
        painter.drawPolygon(outline);
        if (house.hasSolar) {
            painter.drawPixmap(QRectF(shape.solarPosition + QPointF(7.5, 0), QSizeF(45, 45)), m_solarPanel, QRectF());
        }
    }
    const std::optional<HouseShape> hovered = MapGeometry::house(m_hovered);
    if (hovered) {
        const House house = houseData(hovered->id);
        painter.setTransform(houseTransform(*hovered, true) * map);
        QPolygonF outline;
        for (const QPointF &point : hovered->points) {
            outline << point;
        }
        painter.setPen(Qt::NoPen);
        painter.setBrush(QColor(0, 0, 0, 72));
        painter.drawPolygon(outline.translated(5, 7));
        painter.setBrush(house.partOfGrid ? QColor(0x82, 0x82, 0x82) : QColor(0xd9, 0xd9, 0xd9));
        painter.drawPolygon(outline);
        if (house.hasSolar) {
            painter.drawPixmap(QRectF(hovered->solarPosition + QPointF(7.5, 0), QSizeF(45, 45)), m_solarPanel, QRectF());
        }
        painter.setFont(numberFont);
        painter.setPen(QColor(0, 0, 0, house.partOfGrid ? 90 : 50));
        painter.drawText(QPointF(10.5, 24.5), hovered->id);
        painter.setPen(house.partOfGrid ? QColor(0xee, 0xe6, 0xe6) : QColor(0x87, 0x84, 0x84));
        painter.drawText(QPointF(8, 22), hovered->id);
    }
    painter.setTransform(map);
}

// Card with the current and the accumulated values of the hovered house.
void NeighborhoodMap::paintHoverCard(QPainter &painter) const
{
    const std::optional<HouseShape> shape = MapGeometry::house(m_hovered);
    if (!shape) {
        return;
    }
    const House house = houseData(shape->id);
    const HouseDayDetail detail = m_result ? m_result->houseDetail(m_day, house.id) : HouseDayDetail{};
    const QColor generationColor(0xed, 0xbe, 0x00);
    const QColor consumptionColor(0x00, 0x84, 0xff);
    const QColor moneyColor(0x3d, 0x9b, 0x5d);

    std::vector<CardRow> currentRows;
    std::vector<CardRow> totalRows;
    if (house.hasSolar) {
        currentRows.push_back({tr("Power Generation"), Formatting::number(detail.currentPowerGeneration, 1),
                               QStringLiteral("kWh"), generationColor});
        totalRows.push_back({tr("Power Generation"), Formatting::number(detail.totalPowerGeneration, 1),
                             QStringLiteral("kWh"), generationColor});
    }
    currentRows.push_back({tr("Power Consumption"), Formatting::number(detail.currentPowerConsumption, 1),
                           QStringLiteral("kWh"), consumptionColor});
    totalRows.push_back({tr("Power Consumption"), Formatting::number(detail.totalPowerConsumption, 1),
                         QStringLiteral("kWh"), consumptionColor});
    if (house.partOfGrid) {
        if (house.hasSolar) {
            currentRows.push_back({tr("Gains"), Formatting::number(detail.currentGains, 2), QStringLiteral("€"), moneyColor});
            totalRows.push_back({tr("Gains"), Formatting::number(detail.totalGains, 2), QStringLiteral("€"), moneyColor});
        } else {
            currentRows.push_back(
                {tr("Savings"), Formatting::number(detail.currentSavings, 2), QStringLiteral("€"), moneyColor});
            totalRows.push_back({tr("Savings"), Formatting::number(detail.totalSavings, 2), QStringLiteral("€"), moneyColor});
        }
    }

    const double s = m_scale;
    const QFont titleFont = pixelFont(Theme::px(12, s), QFont::Bold, false);
    const QFont subtitleFont = pixelFont(Theme::px(10, s), QFont::Normal, false);
    const QFont labelFont = pixelFont(Theme::px(11, s), QFont::Normal, false);
    const QFont valueFont = pixelFont(Theme::px(13, s), QFont::DemiBold, true);
    const QFont unitFont = pixelFont(Theme::px(10, s), QFont::Medium, false);
    const QFontMetricsF titleMetrics(titleFont);
    const QFontMetricsF subtitleMetrics(subtitleFont);
    const QFontMetricsF labelMetrics(labelFont);
    const QFontMetricsF valueMetrics(valueFont);
    const QFontMetricsF unitMetrics(unitFont);

    const QString currentTitle = tr("CURRENT");
    const QString totalTitle = tr("TOTAL");
    const QString currentSubtitle = Formatting::dayLabel(m_day, m_year);
    const QString totalSubtitle =
        Formatting::dayLabel(1) + QStringLiteral(" – ") + Formatting::dayLabel(m_day, m_year);
    const QString houseTitle = tr("House %1").arg(house.id);

    const double padding = 12.0 * s;
    const double gap = 10.0 * s;
    const double columnGap = 18.0 * s;
    const double rowHeight = std::max(labelMetrics.height(), valueMetrics.height()) + 4.0 * s;
    const double iconSize = 22.0 * s;

    // Measures the width of a column.
    struct Measure {
        const QFontMetricsF &title;
        const QFontMetricsF &subtitle;
        const QFontMetricsF &label;
        const QFontMetricsF &value;
        const QFontMetricsF &unit;
        double gap;
        // Returns the width needed by the title, subtitle and rows.
        double operator()(const QString &titleText, const QString &subtitleText, const std::vector<CardRow> &rows) const
        {
            double result = std::max(title.horizontalAdvance(titleText), subtitle.horizontalAdvance(subtitleText));
            for (const CardRow &row : rows) {
                result = std::max(result, label.horizontalAdvance(row.label) + gap + value.horizontalAdvance(row.value)
                                              + 3.0 + unit.horizontalAdvance(row.unit));
            }
            return result;
        }
    };
    const Measure measure{titleMetrics, subtitleMetrics, labelMetrics, valueMetrics, unitMetrics, gap};
    const double currentWidth = measure(currentTitle, currentSubtitle, currentRows);
    const double totalWidth = measure(totalTitle, totalSubtitle, totalRows);
    const double contentWidth = std::max(currentWidth + columnGap + totalWidth, titleMetrics.horizontalAdvance(houseTitle));
    const double rowsHeight = rowHeight * static_cast<double>(std::max(currentRows.size(), totalRows.size()));
    const double headerHeight = titleMetrics.height() + 6.0 * s;
    const double columnTitleHeight = titleMetrics.height() + subtitleMetrics.height() + 4.0 * s;
    const double cardWidthWithoutPrices = contentWidth + 2.0 * padding;
    // Individual prices of the house (empty = default).
    const double providerPrice =
        m_result ? house.effectiveProviderPrice(m_result->config()) : SimulationConfig{}.averageProviderPrice;
    QString priceLine = tr("Provider price: %1 €/kWh").arg(Formatting::number(providerPrice, 3));
    if (!house.providerPrice.has_value()) {
        priceLine += QStringLiteral(" ") + tr("(default)");
    }
    if (house.hasSolar) {
        const double tariff =
            m_result ? house.effectiveFeedInTariff(m_result->config()) : SimulationConfig{}.feedInTariff;
        priceLine += QStringLiteral("  \u00b7  ") + tr("Feed-in tariff: %1 €/kWh").arg(Formatting::number(tariff, 4));
        if (!house.feedInTariff.has_value()) {
            priceLine += QStringLiteral(" ") + tr("(default)");
        }
    }
    // Solar system of the house: peak power, roof tilt, orientation, yield factor.
    QString systemLine;
    if (house.hasSolar) {
        const double peakPower =
            m_result ? house.effectivePeakPower(m_result->config()) : SimulationConfig{}.installedPowerKwp;
        systemLine = tr("Solar system: %1 kWp \u00b7 %2\u00b0 \u00b7 %3 \u00b7 yield factor %4 %")
                         .arg(Formatting::number(peakPower, 1), Formatting::number(house.roofTilt, 0),
                              SolarOrientation::displayName(house.orientation),
                              Formatting::number(house.yieldFactorPercent(), 1));
    }
    const double lineHeight = subtitleMetrics.height() + 6.0 * s;
    const double priceLineHeight = systemLine.isEmpty() ? lineHeight : 2.0 * lineHeight;
    const double contentWidthWithPrices =
        std::max(contentWidth, std::max(subtitleMetrics.horizontalAdvance(priceLine),
                                        subtitleMetrics.horizontalAdvance(systemLine)));
    const double cardHeight =
        padding + headerHeight + columnTitleHeight + rowsHeight + gap + iconSize + priceLineHeight + padding;
    const double cardWidth = std::max(cardWidthWithoutPrices, contentWidthWithPrices + 2.0 * padding);

    // Place the card above the house, or below it if there is no room.
    const QTransform houseToWidget = houseTransform(*shape, true) * mapTransform();
    QPolygonF outline;
    for (const QPointF &point : shape->points) {
        outline << point;
    }
    const QRectF houseRect = houseToWidget.map(outline).boundingRect();
    double x = houseRect.center().x() - cardWidth / 2.0;
    double y = houseRect.top() - cardHeight - 10.0 * s;
    if (y < 4.0) {
        y = houseRect.bottom() + 10.0 * s;
    }
    x = std::max(4.0, std::min(x, width() - cardWidth - 4.0));
    y = std::max(4.0, std::min(y, height() - cardHeight - 4.0));
    const QRectF card(x, y, cardWidth, cardHeight);

    painter.save();
    painter.setPen(Qt::NoPen);
    for (int layer = 3; layer >= 1; --layer) {
        painter.setBrush(QColor(0, 0, 0, 14));
        painter.drawRoundedRect(card.translated(layer, layer + 1), 10.0 * s, 10.0 * s);
    }
    painter.setBrush(QColor(0xf7, 0xf3, 0xf3));
    painter.drawRoundedRect(card, 10.0 * s, 10.0 * s);

    double cursorY = card.top() + padding;
    painter.setFont(titleFont);
    painter.setPen(QColor(0x3d, 0x3d, 0x3d));
    painter.drawText(QPointF(card.left() + padding, cursorY + titleMetrics.ascent()), houseTitle);
    const QString status = house.partOfGrid ? tr("in grid") : tr("not in grid");
    painter.setFont(subtitleFont);
    painter.setPen(house.partOfGrid ? QColor(0x16, 0xa3, 0x4a) : QColor(0x87, 0x87, 0x87));
    painter.drawText(QPointF(card.right() - padding - subtitleMetrics.horizontalAdvance(status),
                             cursorY + titleMetrics.ascent()),
                     status);
    cursorY += headerHeight;

    // Draws one column (title, subtitle, rows) at the given x position.
    struct ColumnPainter {
        QPainter &painter;
        const QFont &titleFont;
        const QFont &subtitleFont;
        const QFont &labelFont;
        const QFont &valueFont;
        const QFont &unitFont;
        const QFontMetricsF &titleMetrics;
        const QFontMetricsF &subtitleMetrics;
        const QFontMetricsF &labelMetrics;
        const QFontMetricsF &valueMetrics;
        const QFontMetricsF &unitMetrics;
        double rowHeight;
        double spacing;
        // Paints the column contents into the area starting at (left, top) with the given width.
        void operator()(double left, double top, double columnWidth, const QString &title, const QString &subtitle,
                        const std::vector<CardRow> &rows) const
        {
            painter.setFont(titleFont);
            painter.setPen(QColor(0x78, 0x78, 0x78));
            painter.drawText(QPointF(left, top + titleMetrics.ascent()), title);
            painter.setFont(subtitleFont);
            painter.setPen(QColor(0x9a, 0x9a, 0x9a));
            painter.drawText(QPointF(left, top + titleMetrics.height() + subtitleMetrics.ascent()), subtitle);
            double rowTop = top + titleMetrics.height() + subtitleMetrics.height() + spacing;
            for (const CardRow &row : rows) {
                const double baseline = rowTop + rowHeight - 4.0 - valueMetrics.descent();
                painter.setFont(labelFont);
                painter.setPen(QColor(0x5f, 0x5f, 0x5f));
                painter.drawText(QPointF(left, baseline), row.label);
                const double unitWidth = unitMetrics.horizontalAdvance(row.unit);
                const double valueWidth = valueMetrics.horizontalAdvance(row.value);
                painter.setFont(unitFont);
                painter.setPen(QColor(0x8a, 0x8a, 0x8a));
                painter.drawText(QPointF(left + columnWidth - unitWidth, baseline), row.unit);
                painter.setFont(valueFont);
                painter.setPen(row.color);
                painter.drawText(QPointF(left + columnWidth - unitWidth - 3.0 - valueWidth, baseline), row.value);
                rowTop += rowHeight;
            }
        }
    };
    const ColumnPainter column{painter,       titleFont,      subtitleFont, labelFont,    valueFont,
                               unitFont,      titleMetrics,   subtitleMetrics, labelMetrics, valueMetrics,
                               unitMetrics,   rowHeight,      4.0 * s};
    const double columnTop = cursorY;
    const double totalLeft = card.right() - padding - totalWidth;
    column(card.left() + padding, columnTop, currentWidth, currentTitle, currentSubtitle, currentRows);
    painter.setPen(QPen(QColor(0xe3, 0xdc, 0xdc), 1.0));
    painter.drawLine(QPointF(totalLeft - columnGap / 2.0, columnTop),
                     QPointF(totalLeft - columnGap / 2.0, columnTop + columnTitleHeight + rowsHeight));
    column(totalLeft, columnTop, totalWidth, totalTitle, totalSubtitle, totalRows);
    cursorY = columnTop + columnTitleHeight + rowsHeight + gap;

    // Equipment icons: persons (with count), heat pump, electric vehicles.
    double iconX = card.left() + padding;
    const QFont badgeFont = pixelFont(Theme::px(10, s), QFont::Bold, false);
    const QFontMetricsF badgeMetrics(badgeFont);
    // Paints a small count badge at the lower right of an icon.
    struct Badge {
        QPainter &painter;
        const QFont &font;
        const QFontMetricsF &metrics;
        double scale;
        // Paints the number into a circle at the given centre.
        void operator()(const QPointF &center, int count) const
        {
            const double radius = 7.0 * scale;
            painter.setPen(Qt::NoPen);
            painter.setBrush(QColor(0x3d, 0x3d, 0x3d));
            painter.drawEllipse(center, radius, radius);
            painter.setFont(font);
            painter.setPen(Qt::white);
            const QString text = QString::number(count);
            painter.drawText(QPointF(center.x() - metrics.horizontalAdvance(text) / 2.0,
                                     center.y() + metrics.ascent() / 2.0 - metrics.descent() / 2.0),
                             text);
        }
    };
    const Badge badge{painter, badgeFont, badgeMetrics, s};
    painter.drawPixmap(QRectF(iconX, cursorY, iconSize, iconSize), m_people, QRectF());
    badge(QPointF(iconX + iconSize, cursorY + iconSize - 2.0 * s), house.persons);
    iconX += iconSize + 16.0 * s;
    if (house.hasHeatPump) {
        painter.drawPixmap(QRectF(iconX, cursorY, iconSize, iconSize), m_heatPump, QRectF());
        iconX += iconSize + 10.0 * s;
    }
    if (house.evCount > 0) {
        painter.drawPixmap(QRectF(iconX, cursorY, iconSize * 1.3, iconSize), m_electricVehicle, QRectF());
        if (house.evCount > 1) {
            badge(QPointF(iconX + iconSize * 1.3, cursorY + iconSize - 2.0 * s), house.evCount);
        }
    }
    const QString hint = house.partOfGrid ? tr("Click to remove from grid") : tr("Click to add to grid");
    painter.setFont(subtitleFont);
    painter.setPen(QColor(0x9a, 0x9a, 0x9a));
    painter.drawText(QPointF(card.right() - padding - subtitleMetrics.horizontalAdvance(hint),
                             cursorY + iconSize / 2.0 + subtitleMetrics.ascent() / 2.0),
                     hint);
    painter.setPen(QColor(0x5f, 0x5f, 0x5f));
    double lineTop = cursorY + iconSize + 6.0 * s;
    if (!systemLine.isEmpty()) {
        painter.drawText(QPointF(card.left() + padding, lineTop + subtitleMetrics.ascent()), systemLine);
        lineTop += lineHeight;
    }
    painter.drawText(QPointF(card.left() + padding, lineTop + subtitleMetrics.ascent()), priceLine);
    painter.restore();
}

} // namespace NEnergy
