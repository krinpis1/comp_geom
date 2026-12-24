#pragma once

#include <QColor>
#include <QPainterPath>
#include <QPointF>
#include <QString>
#include <QVector>
#include <QWidget>

class QMouseEvent;
class QPaintEvent;
class QPainter;

class PolygonCanvas : public QWidget
{
    Q_OBJECT
public:
    explicit PolygonCanvas(QWidget* parent = nullptr);

public slots:
    void closeCurrentContour();
    void startSecondFigure();
    void applyOperation(int operation);

protected:
    void paintEvent(QPaintEvent* event) override;
    void mousePressEvent(QMouseEvent* event) override;
    void mouseMoveEvent(QMouseEvent* event) override;
    void mouseReleaseEvent(QMouseEvent* event) override;

private:
    using Contour = QVector<QPointF>;
    using Figure = QVector<Contour>;

    enum class FigureId { None, A, B };

    Figure contoursA_;
    Figure contoursB_;
    bool drawingSecondFigure_ = false;
    bool contourOpen_ = false;

    QPainterPath result_;
    bool resultReady_ = false;
    int selectedOperation_ = -1;

    FigureId draggedFigure_ = FigureId::None;
    int draggedContour_ = -1;
    int draggedPoint_ = -1;

    Figure& activeFigure();
    static QPainterPath makePath(const Figure& contours);
    static bool hasArea(const Figure& contours);
    static bool nearestPoint(const Figure& contours, const QPointF& position,
                             double& bestDistanceSquared, int& contourIndex,
                             int& pointIndex);
    void addPoint(const QPointF& position);
    void recalculateResult();
    void drawFigure(QPainter& painter, const Figure& contours,
                    const QColor& lineColor, const QString& prefix) const;
};
