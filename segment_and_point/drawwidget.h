#ifndef DRAWWIDGET_H
#define DRAWWIDGET_H

#include <QPointF>
#include <QWidget>

class QMouseEvent;
class QPaintEvent;

class DrawWidget : public QWidget
{
public:
    explicit DrawWidget(QWidget *parent = nullptr);

protected:
    void paintEvent(QPaintEvent *event) override;
    void mousePressEvent(QMouseEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;
    void mouseReleaseEvent(QMouseEvent *event) override;

private:
    enum class DragPoint
    {
        None,
        A,
        B,
        P
    };

    QPointF pointA_;
    QPointF pointB_;
    QPointF pointP_;

    bool hasA_ = false;
    bool hasB_ = false;
    bool hasP_ = false;

    DragPoint draggedPoint_ = DragPoint::None;
    QPointF dragOffset_;

    bool isPointUnderMouse(const QPointF &point,
                           const QPointF &mousePosition) const;
    DragPoint pointAt(const QPointF &mousePosition) const;
    void updateHoverCursor(const QPointF &mousePosition);
};

#endif // DRAWWIDGET_H
