#include "canvas.h"
#include "geometry.h"

#include <QPainter>
#include <QMouseEvent>
#include <QFont>
#include <QLineF>
#include <algorithm>
#include <limits>

Canvas::Canvas(Mode mode, QWidget* parent) : QWidget(parent), mode_(mode)
{
    setMinimumSize(520, 380);
    setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    setMouseTracking(true);
    setAutoFillBackground(true);
    QPalette pal = palette();
    pal.setColor(QPalette::Window, QColor(250, 250, 252));
    setPalette(pal);
}

void Canvas::buildSingleHull()
{
    hull_ = Geometry::convexHull(points_);
    singleHullReady_ = true;
    update();
}

void Canvas::buildPointTestHull()
{
    hull_ = Geometry::convexHull(points_);
    pointTestHullReady_ = true;
    if (hasTestPoint_)
        testPointInside_ = Geometry::containsPoint(hull_, testPoint_);
    update();
}

void Canvas::buildHullA()
{
    hullA_ = Geometry::convexHull(pointsA_);
    aIsReady_ = true;
    pointsB_.clear();
    hullB_.clear();
    result_ = QPainterPath();
    resultReady_ = false;
    selectedOperation_ = -1;
    update();
}

void Canvas::applyOperation(int operation)
{
    if (!aIsReady_ || pointsB_.isEmpty()) return;
    hullB_ = Geometry::convexHull(pointsB_);
    selectedOperation_ = operation;
    resultReady_ = true;
    recalculateOperation();
    update();
}

int Canvas::nearestPoint(const QVector<QPointF>& points, const QPointF& pos) const
{
    constexpr double radius2 = 12.0 * 12.0;
    int best = -1;
    double bestDistance = radius2;
    for (int i = 0; i < points.size(); ++i) {
        const double dx = points[i].x() - pos.x();
        const double dy = points[i].y() - pos.y();
        const double d2 = dx * dx + dy * dy;
        if (d2 <= bestDistance) {
            bestDistance = d2;
            best = i;
        }
    }
    return best;
}

void Canvas::updateSingleHull()
{
    if (singleHullReady_)
        hull_ = Geometry::convexHull(points_);
}

void Canvas::updatePointTestGeometry()
{
    if (pointTestHullReady_)
        hull_ = Geometry::convexHull(points_);
    if (pointTestHullReady_ && hasTestPoint_)
        testPointInside_ = Geometry::containsPoint(hull_, testPoint_);
}

void Canvas::recalculateOperation()
{
    if (!resultReady_ || selectedOperation_ < 0) return;

    const QPainterPath a = Geometry::polygonPath(hullA_);
    const QPainterPath b = Geometry::polygonPath(hullB_);

    if (selectedOperation_ == 0) result_ = a.intersected(b);
    else if (selectedOperation_ == 1) result_ = a.united(b);
    else if (selectedOperation_ == 2) result_ = a.subtracted(b);
}

void Canvas::updateOperationAfterDrag()
{
    if (dragSet_ == DragSet::A && aIsReady_) {
        hullA_ = Geometry::convexHull(pointsA_);
    } else if (dragSet_ == DragSet::B && resultReady_) {
        hullB_ = Geometry::convexHull(pointsB_);
    }

    // Preserve the selected operation and refresh its highlighted result.
    recalculateOperation();
}

void Canvas::drawPoints(QPainter& painter, const QVector<QPointF>& points,
                        const QColor& color, const QString& prefix)
{
    painter.setFont(QFont(QStringLiteral("Sans Serif"), 9));
    for (int i = 0; i < points.size(); ++i) {
        painter.setPen(Qt::NoPen);
        painter.setBrush(color);
        painter.drawEllipse(points[i], 4.5, 4.5);
        painter.setPen(QColor(45, 45, 50));
        painter.drawText(points[i] + QPointF(7, -7), prefix + QString::number(i + 1));
    }
}

void Canvas::paintEvent(QPaintEvent*)
{
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);
    painter.fillRect(rect(), QColor(250, 250, 252));

    if (mode_ == Mode::SingleHull || mode_ == Mode::PointTest) {
        if (hull_.size() >= 3) {
            painter.setBrush(QColor(50, 115, 230, 55));
            painter.setPen(QPen(QColor(35, 95, 205), 2));
            painter.drawPolygon(hull_);
        } else if (hull_.size() == 2) {
            painter.setBrush(Qt::NoBrush);
            painter.setPen(QPen(QColor(35, 95, 205), 2));
            painter.drawLine(hull_[0], hull_[1]);
        }

        if (mode_ == Mode::SingleHull) {
            drawPoints(painter, points_, QColor(35, 95, 205), QStringLiteral("P"));
        } else {
            drawPoints(painter, points_, QColor(35, 95, 205), QStringLiteral("V"));
            if (hasTestPoint_) {
                const QColor pointColor = testPointInside_ ? QColor(35, 165, 85)
                                                           : QColor(145, 145, 150);
                painter.setPen(QPen(pointColor.darker(115), 1.2));
                painter.setBrush(pointColor);
                painter.drawEllipse(testPoint_, 5.5, 5.5);
                painter.setFont(QFont(QStringLiteral("Sans Serif"), 10, QFont::DemiBold));
                painter.setPen(pointColor);
                painter.drawText(testPoint_ + QPointF(9, -9),
                                 testPointInside_ ? QStringLiteral("in") : QStringLiteral("out"));
            }
        }
        return;
    }

    if (hullA_.size() >= 3) {
        painter.setBrush(QColor(45, 115, 235, 65));
        painter.setPen(QPen(QColor(35, 95, 205), 2));
        painter.drawPolygon(hullA_);
    }
    if (hullB_.size() >= 3) {
        painter.setBrush(QColor(235, 105, 65, 65));
        painter.setPen(QPen(QColor(205, 75, 45), 2));
        painter.drawPolygon(hullB_);
    }
    if (resultReady_) {
        painter.setBrush(QColor(255, 205, 35, 145));
        painter.setPen(QPen(QColor(180, 125, 0), 2.5));
        painter.drawPath(result_);
    }
    drawPoints(painter, pointsA_, QColor(35, 95, 205), QStringLiteral("A"));
    drawPoints(painter, pointsB_, QColor(205, 75, 45), QStringLiteral("B"));
}

void Canvas::mousePressEvent(QMouseEvent* event)
{
    if (event->button() != Qt::LeftButton) return;
    const QPointF pos = event->position();

    if (mode_ == Mode::SingleHull) {
        draggedIndex_ = nearestPoint(points_, pos);
        if (draggedIndex_ >= 0) dragSet_ = DragSet::Single;
        else {
            points_.push_back(pos);
            // Before the first calculation, collect points only.
            // After it, every added point immediately updates the hull.
            updateSingleHull();
        }
    } else if (mode_ == Mode::PointTest) {
        const int vertexIndex = nearestPoint(points_, pos);
        const double pointDistance2 = hasTestPoint_
            ? QLineF(testPoint_, pos).length() * QLineF(testPoint_, pos).length()
            : std::numeric_limits<double>::max();
        constexpr double hitRadius2 = 12.0 * 12.0;

        if (hasTestPoint_ && pointDistance2 <= hitRadius2
            && (vertexIndex < 0
                || pointDistance2 <= QLineF(points_[vertexIndex], pos).length()
                                    * QLineF(points_[vertexIndex], pos).length())) {
            dragSet_ = DragSet::TestPoint;
            draggedIndex_ = 0;
        } else if (vertexIndex >= 0) {
            draggedIndex_ = vertexIndex;
            dragSet_ = DragSet::TestPolygon;
        } else if (!pointTestHullReady_) {
            points_.push_back(pos);
        } else if (!hasTestPoint_) {
            // The first click after building the hull creates the test point P.
            testPoint_ = pos;
            hasTestPoint_ = true;
            updatePointTestGeometry();
        } else {
            // Later clicks add more polygon vertices; the hull and P's status update.
            points_.push_back(pos);
            updatePointTestGeometry();
        }
    } else if (!aIsReady_) {
        draggedIndex_ = nearestPoint(pointsA_, pos);
        if (draggedIndex_ >= 0) dragSet_ = DragSet::A;
        else pointsA_.push_back(pos);
    } else {
        // A and B points remain draggable after the operation is selected.
        const int indexA = nearestPoint(pointsA_, pos);
        const int indexB = nearestPoint(pointsB_, pos);

        if (indexA >= 0 && indexB >= 0) {
            const double distanceA = QLineF(pointsA_[indexA], pos).length();
            const double distanceB = QLineF(pointsB_[indexB], pos).length();
            if (distanceA <= distanceB) {
                draggedIndex_ = indexA;
                dragSet_ = DragSet::A;
            } else {
                draggedIndex_ = indexB;
                dragSet_ = DragSet::B;
            }
        } else if (indexA >= 0) {
            draggedIndex_ = indexA;
            dragSet_ = DragSet::A;
        } else if (indexB >= 0) {
            draggedIndex_ = indexB;
            dragSet_ = DragSet::B;
        } else {
            pointsB_.push_back(pos);
            resultReady_ = false;
            selectedOperation_ = -1;
            result_ = QPainterPath();
            hullB_.clear();
        }
    }
    update();
}

void Canvas::mouseMoveEvent(QMouseEvent* event)
{
    if (!(event->buttons() & Qt::LeftButton) || draggedIndex_ < 0) return;
    const QPointF pos = event->position();
    if (dragSet_ == DragSet::Single && draggedIndex_ < points_.size()) {
        points_[draggedIndex_] = pos;
        updateSingleHull();
    } else if (dragSet_ == DragSet::TestPolygon && draggedIndex_ < points_.size()) {
        points_[draggedIndex_] = pos;
        updatePointTestGeometry();
    } else if (dragSet_ == DragSet::TestPoint && hasTestPoint_) {
        testPoint_ = pos;
        updatePointTestGeometry();
    } else if (dragSet_ == DragSet::A && draggedIndex_ < pointsA_.size()) {
        pointsA_[draggedIndex_] = pos;
        updateOperationAfterDrag();
    } else if (dragSet_ == DragSet::B && draggedIndex_ < pointsB_.size()) {
        pointsB_[draggedIndex_] = pos;
        updateOperationAfterDrag();
    }
    update();
}

void Canvas::mouseReleaseEvent(QMouseEvent*)
{
    draggedIndex_ = -1;
    dragSet_ = DragSet::None;
}
