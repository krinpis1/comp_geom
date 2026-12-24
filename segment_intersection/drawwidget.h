#ifndef DRAWWIDGET_H
#define DRAWWIDGET_H

#include "geometry.h"

#include <QPointF>
#include <QWidget>

class QMouseEvent;
class QPaintEvent;
class QPainter;

class DrawWidget : public QWidget
{
    Q_OBJECT

public:
    explicit DrawWidget(QWidget *parent = nullptr);

    int pointCount() const;
    bool hasAllPoints() const;
    void calculateIntersection();
    void clearPoints();

signals:
    void stateChanged();

protected:
    void paintEvent(QPaintEvent *event) override;
    void mousePressEvent(QMouseEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;
    void mouseReleaseEvent(QMouseEvent *event) override;

private:
    enum class DragTarget { None, A, B, C, D };

    QPointF points[4];
    int pointsSet = 0;

    DragTarget dragging = DragTarget::None;
    QPointF dragOffset;

    bool resultVisible = false;
    IntersectionResult intersection;

    DragTarget hitTest(const QPointF &position) const;
    void setPoint(DragTarget target, const QPointF &position);
    QPointF pointFor(DragTarget target) const;
    void recalculateIfNeeded();
    void drawPoint(QPainter &painter, int index) const;
    void drawIntersection(QPainter &painter) const;
};

#endif // DRAWWIDGET_H
