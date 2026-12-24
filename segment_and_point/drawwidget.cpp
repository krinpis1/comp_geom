#include "drawwidget.h"

#include <QLineF>
#include <QMouseEvent>
#include <QPainter>
#include <QPen>

namespace
{
constexpr qreal PointRadius = 6.0;
constexpr qreal HitRadius = 12.0;
}

DrawWidget::DrawWidget(QWidget *parent)
    : QWidget(parent)
{
    setMinimumSize(600, 400);
    setMouseTracking(true);
}

void DrawWidget::paintEvent(QPaintEvent *event)
{
    Q_UNUSED(event);

    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);
    painter.fillRect(rect(), Qt::white);

    // Draw the segment first so that the points remain visible on top of it.
    if (hasA_ && hasB_)
    {
        painter.setPen(QPen(Qt::black, 2));
        painter.drawLine(pointA_, pointB_);
    }

    auto drawPoint = [&painter](const QPointF &point,
                                const QString &label,
                                const QColor &color)
    {
        painter.setPen(QPen(color, 1));
        painter.setBrush(color);
        painter.drawEllipse(point, PointRadius, PointRadius);

        painter.setPen(Qt::black);
        painter.drawText(point + QPointF(10, -10), label);
    };

    if (hasA_)
        drawPoint(pointA_, QStringLiteral("A"), QColor(35, 105, 220));

    if (hasB_)
        drawPoint(pointB_, QStringLiteral("B"), QColor(35, 105, 220));

    if (hasP_)
        drawPoint(pointP_, QStringLiteral("P"), QColor(220, 65, 65));
}

void DrawWidget::mousePressEvent(QMouseEvent *event)
{
    if (event->button() != Qt::LeftButton)
    {
        QWidget::mousePressEvent(event);
        return;
    }

#if QT_VERSION >= QT_VERSION_CHECK(6, 0, 0)
    const QPointF mousePosition = event->position();
#else
    const QPointF mousePosition = event->localPos();
#endif

    const DragPoint selectedPoint = pointAt(mousePosition);

    if (selectedPoint != DragPoint::None)
    {
        draggedPoint_ = selectedPoint;

        switch (draggedPoint_)
        {
        case DragPoint::A:
            dragOffset_ = pointA_ - mousePosition;
            break;
        case DragPoint::B:
            dragOffset_ = pointB_ - mousePosition;
            break;
        case DragPoint::P:
            dragOffset_ = pointP_ - mousePosition;
            break;
        case DragPoint::None:
            break;
        }

        setCursor(Qt::ClosedHandCursor);
        event->accept();
        return;
    }

    // Empty-space clicks create the points in the order A, B, P.
    if (!hasA_)
    {
        pointA_ = mousePosition;
        hasA_ = true;
    }
    else if (!hasB_)
    {
        pointB_ = mousePosition;
        hasB_ = true;
    }
    else if (!hasP_)
    {
        pointP_ = mousePosition;
        hasP_ = true;
    }

    update();
    event->accept();
}

void DrawWidget::mouseMoveEvent(QMouseEvent *event)
{
#if QT_VERSION >= QT_VERSION_CHECK(6, 0, 0)
    const QPointF mousePosition = event->position();
#else
    const QPointF mousePosition = event->localPos();
#endif

    if (draggedPoint_ == DragPoint::None)
    {
        updateHoverCursor(mousePosition);
        QWidget::mouseMoveEvent(event);
        return;
    }

    const QPointF newPosition = mousePosition + dragOffset_;

    switch (draggedPoint_)
    {
    case DragPoint::A:
        pointA_ = newPosition;
        break;
    case DragPoint::B:
        pointB_ = newPosition;
        break;
    case DragPoint::P:
        pointP_ = newPosition;
        break;
    case DragPoint::None:
        break;
    }

    update();
    event->accept();
}

void DrawWidget::mouseReleaseEvent(QMouseEvent *event)
{
    if (event->button() == Qt::LeftButton)
    {
        draggedPoint_ = DragPoint::None;
#if QT_VERSION >= QT_VERSION_CHECK(6, 0, 0)
        updateHoverCursor(event->position());
#else
        updateHoverCursor(event->localPos());
#endif
        event->accept();
        return;
    }

    QWidget::mouseReleaseEvent(event);
}

bool DrawWidget::isPointUnderMouse(const QPointF &point,
                                   const QPointF &mousePosition) const
{
    return QLineF(point, mousePosition).length() <= HitRadius;
}

DrawWidget::DragPoint DrawWidget::pointAt(const QPointF &mousePosition) const
{
    DragPoint nearestPoint = DragPoint::None;
    qreal nearestDistance = HitRadius;

    auto checkPoint = [&](const QPointF &point, bool exists, DragPoint candidate)
    {
        if (!exists)
            return;

        const qreal distance = QLineF(point, mousePosition).length();
        if (distance <= nearestDistance)
        {
            nearestDistance = distance;
            nearestPoint = candidate;
        }
    };

    checkPoint(pointA_, hasA_, DragPoint::A);
    checkPoint(pointB_, hasB_, DragPoint::B);
    checkPoint(pointP_, hasP_, DragPoint::P);

    return nearestPoint;
}

void DrawWidget::updateHoverCursor(const QPointF &mousePosition)
{
    setCursor(pointAt(mousePosition) == DragPoint::None
                  ? Qt::ArrowCursor
                  : Qt::OpenHandCursor);
}
