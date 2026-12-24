#include "geometry.h"

#include <algorithm>
#include <cmath>
#include <vector>

namespace {
constexpr double eps = 1e-9;

double cross(const QPointF& o, const QPointF& a, const QPointF& b)
{
    return (a.x() - o.x()) * (b.y() - o.y())
         - (a.y() - o.y()) * (b.x() - o.x());
}

double distanceSquared(const QPointF& a, const QPointF& b)
{
    const double dx = a.x() - b.x();
    const double dy = a.y() - b.y();
    return dx * dx + dy * dy;
}

bool onSegment(const QPointF& a, const QPointF& b, const QPointF& p)
{
    const double abx = b.x() - a.x();
    const double aby = b.y() - a.y();
    const double apx = p.x() - a.x();
    const double apy = p.y() - a.y();
    const double determinant = abx * apy - aby * apx;
    const double tolerance = eps * std::max(1.0, std::abs(abx * apy) + std::abs(aby * apx));
    if (std::abs(determinant) > tolerance) return false;

    const double dot = (p.x() - a.x()) * (p.x() - b.x())
                     + (p.y() - a.y()) * (p.y() - b.y());
    const double scale = std::max(1.0, std::abs(abx) + std::abs(aby));
    return dot <= eps * scale;
}
}

namespace Geometry {

QPolygonF convexHull(const QVector<QPointF>& input)
{
    std::vector<QPointF> points(input.begin(), input.end());
    std::sort(points.begin(), points.end(), [](const QPointF& a, const QPointF& b) {
        if (std::abs(a.x() - b.x()) > eps) return a.x() < b.x();
        return a.y() < b.y();
    });
    points.erase(std::unique(points.begin(), points.end(), [](const QPointF& a, const QPointF& b) {
        return distanceSquared(a, b) <= eps * eps;
    }), points.end());

    if (points.size() <= 2) {
        QPolygonF result;
        for (const auto& p : points) result << p;
        return result;
    }

    // Graham scan starts at the lowest point (leftmost in a tie).
    const auto pivotIt = std::min_element(points.begin(), points.end(), [](const QPointF& a, const QPointF& b) {
        if (std::abs(a.y() - b.y()) > eps) return a.y() < b.y();
        return a.x() < b.x();
    });
    const QPointF pivot = *pivotIt;
    points.erase(pivotIt);

    std::sort(points.begin(), points.end(), [&pivot](const QPointF& a, const QPointF& b) {
        const double turn = cross(pivot, a, b);
        if (std::abs(turn) > eps) return turn > 0.0;
        return distanceSquared(pivot, a) < distanceSquared(pivot, b);
    });

    std::vector<QPointF> hull;
    hull.push_back(pivot);
    for (const auto& p : points) {
        while (hull.size() >= 2 && cross(hull[hull.size() - 2], hull.back(), p) <= eps)
            hull.pop_back();
        hull.push_back(p);
    }

    QPolygonF result;
    for (const auto& p : hull) result << p;
    return result;
}

QPainterPath polygonPath(const QPolygonF& polygon)
{
    QPainterPath path;
    if (polygon.size() < 3) return path;
    path.addPolygon(polygon);
    path.closeSubpath();
    return path;
}

bool containsPoint(const QPolygonF& hull, const QPointF& point)
{
    if (hull.isEmpty()) return false;
    if (hull.size() == 1)
        return distanceSquared(hull.first(), point) <= eps * eps;
    if (hull.size() == 2)
        return onSegment(hull[0], hull[1], point);

    int orientation = 0;
    for (int i = 0; i < hull.size(); ++i) {
        const QPointF& a = hull[i];
        const QPointF& b = hull[(i + 1) % hull.size()];
        const double value = cross(a, b, point);
        const double abx = b.x() - a.x();
        const double aby = b.y() - a.y();
        const double apx = point.x() - a.x();
        const double apy = point.y() - a.y();
        const double tolerance = eps * std::max(1.0, std::abs(abx * apy) + std::abs(aby * apx));

        if (std::abs(value) <= tolerance) {
            if (onSegment(a, b, point)) return true;
            continue;
        }

        const int current = value > 0.0 ? 1 : -1;
        if (orientation == 0) orientation = current;
        else if (orientation != current) return false;
    }

    return orientation != 0;
}

}
