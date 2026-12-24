#include "polygon_canvas.h"

#include <QMouseEvent>
#include <QPainter>
#include <QPen>
#include <QFont>
#include <QSizePolicy>
#include <QPalette>

namespace {
constexpr double kPointHitRadius = 12.0;

QColor backgroundColor()
{
    return QColor(250, 250, 252);
}
}

PolygonCanvas::PolygonCanvas(QWidget* parent) : QWidget(parent)
{
    setMinimumSize(520, 380);
    setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    setMouseTracking(true);
    setAutoFillBackground(true);

    QPalette pal = palette();
    pal.setColor(QPalette::Window, backgroundColor());
    setPalette(pal);
}

PolygonCanvas::Figure& PolygonCanvas::activeFigure()
{
    return drawingSecondFigure_ ? contoursB_ : contoursA_;
}

QPainterPath PolygonCanvas::makePath(const Figure& contours)
{
    QPainterPath path;
    path.setFillRule(Qt::OddEvenFill);

    for (const Contour& contour : contours) {
        if (contour.size() < 3)
            continue;

        path.moveTo(contour.first());
        for (int i = 1; i < contour.size(); ++i)
            path.lineTo(contour[i]);
        path.closeSubpath();
    }

    return path;
}

bool PolygonCanvas::hasArea(const Figure& contours)
{
    for (const Contour& contour : contours) {
        if (contour.size() >= 3)
            return true;
    }
    return false;
}

void PolygonCanvas::closeCurrentContour()
{
    contourOpen_ = false;
    update();
}

void PolygonCanvas::startSecondFigure()
{
    if (drawingSecondFigure_ || !hasArea(contoursA_))
        return;

    closeCurrentContour();
    drawingSecondFigure_ = true;
    contourOpen_ = false;
    update();
}

void PolygonCanvas::applyOperation(int operation)
{
    if (operation < 0 || operation > 2 || !drawingSecondFigure_
        || !hasArea(contoursA_) || !hasArea(contoursB_)) {
        return;
    }

    closeCurrentContour();
    selectedOperation_ = operation;
    resultReady_ = true;
    recalculateResult();
    update();
}

void PolygonCanvas::addPoint(const QPointF& position)
{
    Figure& current = activeFigure();
    if (!contourOpen_ || current.isEmpty()) {
        current.push_back(Contour{});
        contourOpen_ = true;
    }

    current.last().push_back(position);
    if (resultReady_)
        recalculateResult();
}

void PolygonCanvas::recalculateResult()
{
    if (!resultReady_ || selectedOperation_ < 0)
        return;

    const QPainterPath a = makePath(contoursA_);
    const QPainterPath b = makePath(contoursB_);

    switch (selectedOperation_) {
    case 0:
        result_ = a.intersected(b);
        break;
    case 1:
        result_ = a.united(b);
        break;
    case 2:
        result_ = a.subtracted(b);
        break;
    default:
        result_ = QPainterPath();
        break;
    }
}

bool PolygonCanvas::nearestPoint(const Figure& contours, const QPointF& position,
                                 double& bestDistanceSquared, int& contourIndex,
                                 int& pointIndex)
{
    bool found = false;
    const double limitSquared = kPointHitRadius * kPointHitRadius;

    for (int c = 0; c < contours.size(); ++c) {
        for (int p = 0; p < contours[c].size(); ++p) {
            const QPointF delta = contours[c][p] - position;
            const double distanceSquared = delta.x() * delta.x() + delta.y() * delta.y();
            if (distanceSquared <= limitSquared && distanceSquared <= bestDistanceSquared) {
                bestDistanceSquared = distanceSquared;
                contourIndex = c;
                pointIndex = p;
                found = true;
            }
        }
    }

    return found;
}

void PolygonCanvas::drawFigure(QPainter& painter, const Figure& contours,
                               const QColor& lineColor, const QString& prefix) const
{
    painter.setFont(QFont(QStringLiteral("Sans Serif"), 9));
    int pointNumber = 1;

    for (const Contour& contour : contours) {
        if (contour.size() >= 2) {
            QPainterPath outline;
            outline.moveTo(contour.first());
            for (int i = 1; i < contour.size(); ++i)
                outline.lineTo(contour[i]);
            if (contour.size() >= 3)
                outline.closeSubpath();
            painter.setBrush(Qt::NoBrush);
            painter.setPen(QPen(lineColor, 2.0));
            painter.drawPath(outline);
        }

        for (const QPointF& point : contour) {
            painter.setPen(Qt::NoPen);
            painter.setBrush(lineColor);
            painter.drawEllipse(point, 4.5, 4.5);
            painter.setPen(QColor(45, 45, 50));
            painter.drawText(point + QPointF(7, -7),
                             prefix + QString::number(pointNumber));
            ++pointNumber;
        }
    }
}

void PolygonCanvas::paintEvent(QPaintEvent*)
{
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);
    painter.fillRect(rect(), backgroundColor());

    const QPainterPath pathA = makePath(contoursA_);
    const QPainterPath pathB = makePath(contoursB_);

    painter.fillPath(pathA, QColor(45, 115, 235, 65));
    painter.setBrush(Qt::NoBrush);
    painter.setPen(QPen(QColor(35, 95, 205), 2.0));
    painter.drawPath(pathA);

    painter.fillPath(pathB, QColor(235, 105, 65, 65));
    painter.setBrush(Qt::NoBrush);
    painter.setPen(QPen(QColor(205, 75, 45), 2.0));
    painter.drawPath(pathB);

    if (resultReady_) {
        painter.fillPath(result_, QColor(255, 205, 35, 155));
        painter.setBrush(Qt::NoBrush);
        painter.setPen(QPen(QColor(180, 125, 0), 2.5));
        painter.drawPath(result_);
    }

    drawFigure(painter, contoursA_, QColor(35, 95, 205), QStringLiteral("A"));
    drawFigure(painter, contoursB_, QColor(205, 75, 45), QStringLiteral("B"));
}

void PolygonCanvas::mousePressEvent(QMouseEvent* event)
{
    if (event->button() != Qt::LeftButton)
        return;

    const QPointF position = event->position();
    double bestDistanceSquared = kPointHitRadius * kPointHitRadius;
    int contourA = -1;
    int pointA = -1;
    int contourB = -1;
    int pointB = -1;

    const bool hitA = nearestPoint(contoursA_, position,
                                   bestDistanceSquared, contourA, pointA);
    const bool hitB = nearestPoint(contoursB_, position,
                                   bestDistanceSquared, contourB, pointB);

    if (hitA || hitB) {
        // Both figures remain editable. The nearest point wins if points overlap.
        if (hitB) {
            draggedFigure_ = FigureId::B;
            draggedContour_ = contourB;
            draggedPoint_ = pointB;
        } else {
            draggedFigure_ = FigureId::A;
            draggedContour_ = contourA;
            draggedPoint_ = pointA;
        }
        update();
        return;
    }

    addPoint(position);
    update();
}

void PolygonCanvas::mouseMoveEvent(QMouseEvent* event)
{
    if (!(event->buttons() & Qt::LeftButton)
        || draggedFigure_ == FigureId::None
        || draggedContour_ < 0 || draggedPoint_ < 0) {
        return;
    }

    Figure& target = draggedFigure_ == FigureId::A ? contoursA_ : contoursB_;
    if (draggedContour_ >= target.size()
        || draggedPoint_ >= target[draggedContour_].size()) {
        return;
    }

    target[draggedContour_][draggedPoint_] = event->position();
    if (resultReady_)
        recalculateResult();
    update();
}

void PolygonCanvas::mouseReleaseEvent(QMouseEvent*)
{
    draggedFigure_ = FigureId::None;
    draggedContour_ = -1;
    draggedPoint_ = -1;
}
