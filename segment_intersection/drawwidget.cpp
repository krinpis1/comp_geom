#include "drawwidget.h"

#include <QMouseEvent>
#include <QPainter>
#include <QPen>
#include <QtGlobal>

#include <algorithm>

namespace
{
constexpr double HitRadius = 13.0;
constexpr double PointRadius = 5.5;

QPointF mousePosition(const QMouseEvent *event)
{
#if QT_VERSION >= QT_VERSION_CHECK(6, 0, 0)
    return event->position();
#else
    return event->localPos();
#endif
}

QColor segmentColor(int index)
{
    return index == 0 ? QColor(40, 105, 190) : QColor(135, 85, 190);
}

bool isInside(const QRectF &rect, const QPointF &point)
{
    return rect.adjusted(-2.0, -2.0, 2.0, 2.0).contains(point);
}
} // namespace

DrawWidget::DrawWidget(QWidget *parent)
    : QWidget(parent)
{
    setMinimumSize(560, 390);
    setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    setMouseTracking(true);
    setAutoFillBackground(false);
}

int DrawWidget::pointCount() const
{
    return pointsSet;
}

bool DrawWidget::hasAllPoints() const
{
    return pointsSet == 4;
}

void DrawWidget::calculateIntersection()
{
    if (!hasAllPoints())
        return;

    resultVisible = true;
    intersection = intersectSegments(points[0], points[1], points[2], points[3]);
    update();
    emit stateChanged();
}

void DrawWidget::clearPoints()
{
    pointsSet = 0;
    dragging = DragTarget::None;
    resultVisible = false;
    intersection = IntersectionResult{};
    update();
    emit stateChanged();
}

void DrawWidget::recalculateIfNeeded()
{
    if (resultVisible && hasAllPoints())
        intersection = intersectSegments(points[0], points[1], points[2], points[3]);
}

DrawWidget::DragTarget DrawWidget::hitTest(const QPointF &position) const
{
    const double radiusSquared = HitRadius * HitRadius;
    double bestDistance = radiusSquared;
    DragTarget bestTarget = DragTarget::None;

    const DragTarget targets[] = {
        DragTarget::A, DragTarget::B, DragTarget::C, DragTarget::D
    };

    for (int i = 0; i < pointsSet; ++i)
    {
        const double distance = distanceSquared(position, points[i]);
        if (distance <= bestDistance)
        {
            bestDistance = distance;
            bestTarget = targets[i];
        }
    }

    return bestTarget;
}

QPointF DrawWidget::pointFor(DragTarget target) const
{
    switch (target)
    {
    case DragTarget::A: return points[0];
    case DragTarget::B: return points[1];
    case DragTarget::C: return points[2];
    case DragTarget::D: return points[3];
    case DragTarget::None: break;
    }

    return QPointF();
}

void DrawWidget::setPoint(DragTarget target, const QPointF &position)
{
    switch (target)
    {
    case DragTarget::A: points[0] = position; break;
    case DragTarget::B: points[1] = position; break;
    case DragTarget::C: points[2] = position; break;
    case DragTarget::D: points[3] = position; break;
    case DragTarget::None: break;
    }
}

void DrawWidget::paintEvent(QPaintEvent *event)
{
    Q_UNUSED(event);

    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);
    painter.fillRect(rect(), QColor(255, 255, 255));

    // Ненавязчивая сетка помогает ориентироваться при расстановке точек.
    painter.setPen(QPen(QColor(241, 243, 246), 1));
    constexpr int gridStep = 25;
    for (int x = gridStep; x < width(); x += gridStep)
        painter.drawLine(x, 0, x, height());
    for (int y = gridStep; y < height(); y += gridStep)
        painter.drawLine(0, y, width(), y);

    // Отрезок AB — синий, CD — фиолетовый.
    if (pointsSet >= 2)
    {
        painter.setPen(QPen(segmentColor(0), 2.5));
        painter.drawLine(points[0], points[1]);
    }

    if (pointsSet >= 4)
    {
        painter.setPen(QPen(segmentColor(1), 2.5));
        painter.drawLine(points[2], points[3]);
    }

    for (int i = 0; i < pointsSet; ++i)
        drawPoint(painter, i);

    if (resultVisible)
        drawIntersection(painter);
}

void DrawWidget::drawPoint(QPainter &painter, int index) const
{
    const QPointF position = points[index];
    const QString labels[] = {
        QStringLiteral("A"), QStringLiteral("B"),
        QStringLiteral("C"), QStringLiteral("D")
    };
    const QColor colors[] = {
        segmentColor(0), segmentColor(0),
        segmentColor(1), segmentColor(1)
    };

    painter.setPen(QPen(colors[index], 2));
    painter.setBrush(Qt::white);
    painter.drawEllipse(position, PointRadius, PointRadius);

    painter.setPen(QPen(QColor(35, 40, 48), 1));
    painter.drawText(position + QPointF(9, -9), labels[index]);
}

void DrawWidget::drawIntersection(QPainter &painter) const
{
    switch (intersection.kind)
    {
    case IntersectionKind::Point:
    {
        const QColor color = (intersection.firstEndpoint || intersection.secondEndpoint)
                                 ? QColor(225, 135, 35)
                                 : QColor(35, 160, 95);
        const QPointF p = intersection.point;

        painter.setPen(QPen(color, 2.5));
        painter.setBrush(QColor(color.red(), color.green(), color.blue(), 45));
        painter.drawEllipse(p, 8.0, 8.0);
        painter.drawLine(p + QPointF(-11, 0), p + QPointF(11, 0));
        painter.drawLine(p + QPointF(0, -11), p + QPointF(0, 11));
        painter.setPen(QPen(color, 1));
        painter.drawText(p + QPointF(11, 17), QStringLiteral("P"));
        break;
    }

    case IntersectionKind::Overlap:
        painter.setPen(QPen(QColor(230, 125, 35), 7,
                            Qt::SolidLine, Qt::RoundCap));
        painter.drawLine(intersection.overlapStart, intersection.overlapEnd);
        painter.setBrush(QColor(230, 125, 35));
        painter.setPen(Qt::NoPen);
        painter.drawEllipse(intersection.overlapStart, 4.0, 4.0);
        painter.drawEllipse(intersection.overlapEnd, 4.0, 4.0);
        break;

    case IntersectionKind::LinesIntersectOutside:
        if (isInside(rect(), intersection.point))
        {
            const QPointF p = intersection.point;
            painter.setPen(QPen(QColor(125, 130, 138), 1.8, Qt::DashLine));
            painter.setBrush(Qt::NoBrush);
            painter.drawEllipse(p, 7.0, 7.0);
            painter.drawLine(p + QPointF(-10, -10), p + QPointF(10, 10));
            painter.drawLine(p + QPointF(-10, 10), p + QPointF(10, -10));
        }
        break;

    case IntersectionKind::NoIntersection:
    case IntersectionKind::Parallel:
    case IntersectionKind::CollinearDisjoint:
        break;
    }
}

void DrawWidget::mousePressEvent(QMouseEvent *event)
{
    if (event->button() != Qt::LeftButton)
        return;

    const QPointF position = mousePosition(event);
    const DragTarget target = hitTest(position);

    if (target != DragTarget::None)
    {
        dragging = target;
        dragOffset = pointFor(target) - position;
        setCursor(Qt::ClosedHandCursor);
        return;
    }

    if (pointsSet < 4)
    {
        points[pointsSet] = position;
        ++pointsSet;
        recalculateIfNeeded();
        update();
        emit stateChanged();
    }
}

void DrawWidget::mouseMoveEvent(QMouseEvent *event)
{
    const QPointF position = mousePosition(event);

    if (dragging != DragTarget::None)
    {
        const QPointF rawPosition = position + dragOffset;
        const double margin = PointRadius + 2.0;
        const QPointF boundedPosition(
            std::clamp(rawPosition.x(), margin, std::max(margin, width() - margin)),
            std::clamp(rawPosition.y(), margin, std::max(margin, height() - margin)));

        setPoint(dragging, boundedPosition);
        recalculateIfNeeded();
        update();
        emit stateChanged();
        return;
    }

    setCursor(hitTest(position) == DragTarget::None
                  ? Qt::CrossCursor
                  : Qt::OpenHandCursor);
}

void DrawWidget::mouseReleaseEvent(QMouseEvent *event)
{
    if (event->button() == Qt::LeftButton)
    {
        dragging = DragTarget::None;
        setCursor(Qt::CrossCursor);
    }
}
