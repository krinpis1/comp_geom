#pragma once

#include <QPointF>
#include <QPolygonF>
#include <QPainterPath>
#include <QVector>

namespace Geometry {

// Graham scan. Duplicate points and collinear input are handled safely.
QPolygonF convexHull(const QVector<QPointF>& points);
QPainterPath polygonPath(const QPolygonF& polygon);

// Boundary points are considered to belong to the convex hull.
bool containsPoint(const QPolygonF& hull, const QPointF& point);

}
