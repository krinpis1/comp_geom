#pragma once

#include <QWidget>
#include <QVector>
#include <QPolygonF>
#include <QPainterPath>
#include <QColor>

class Canvas : public QWidget
{
    Q_OBJECT
public:
    enum class Mode { SingleHull, Operations, PointTest };
    explicit Canvas(Mode mode, QWidget* parent = nullptr);

    void buildSingleHull();
    void buildHullA();
    void applyOperation(int operation);
    void buildPointTestHull();

protected:
    void paintEvent(QPaintEvent* event) override;
    void mousePressEvent(QMouseEvent* event) override;
    void mouseMoveEvent(QMouseEvent* event) override;
    void mouseReleaseEvent(QMouseEvent* event) override;

private:
    Mode mode_;
    QVector<QPointF> points_;
    QVector<QPointF> pointsA_;
    QVector<QPointF> pointsB_;
    QPolygonF hull_;
    QPolygonF hullA_;
    QPolygonF hullB_;
    QPainterPath result_;
    bool singleHullReady_ = false;
    bool pointTestHullReady_ = false;
    bool hasTestPoint_ = false;
    QPointF testPoint_;
    bool testPointInside_ = false;
    bool aIsReady_ = false;
    bool resultReady_ = false;
    int selectedOperation_ = -1;
    int draggedIndex_ = -1;
    enum class DragSet { None, Single, A, B, TestPolygon, TestPoint } dragSet_ = DragSet::None;

    int nearestPoint(const QVector<QPointF>& points, const QPointF& pos) const;
    void updateSingleHull();
    void updatePointTestGeometry();
    void updateOperationAfterDrag();
    void recalculateOperation();
    void drawPoints(QPainter& painter, const QVector<QPointF>& points,
                    const QColor& color, const QString& prefix);
};
