#include "geometry.h"

#include <algorithm>
#include <cmath>

namespace
{
constexpr double Epsilon = 1e-9;
constexpr double ParameterEpsilon = 1e-8;

QPointF subtract(const QPointF &a, const QPointF &b)
{
    return QPointF(a.x() - b.x(), a.y() - b.y());
}

double dot(const QPointF &a, const QPointF &b)
{
    return a.x() * b.x() + a.y() * b.y();
}

double cross(const QPointF &a, const QPointF &b)
{
    return a.x() * b.y() - a.y() * b.x();
}

double lengthSquared(const QPointF &v)
{
    return dot(v, v);
}

double length(const QPointF &v)
{
    return std::sqrt(lengthSquared(v));
}

bool almostZero(double value, double scale = 1.0)
{
    return std::abs(value) <= Epsilon * std::max(1.0, scale);
}

bool isEndpointParameter(double value)
{
    return std::abs(value) <= ParameterEpsilon ||
           std::abs(value - 1.0) <= ParameterEpsilon;
}

bool pointOnSegment(const QPointF &point,
                    const QPointF &a,
                    const QPointF &b,
                    double *parameter = nullptr)
{
    const QPointF direction = subtract(b, a);
    const QPointF fromA = subtract(point, a);
    const double denominator = lengthSquared(direction);

    if (denominator <= Epsilon * Epsilon)
        return distanceSquared(point, a) <= Epsilon * Epsilon;

    const double crossValue = cross(direction, fromA);
    const double scale = length(direction) * length(fromA);
    if (!almostZero(crossValue, scale))
        return false;

    const double t = dot(fromA, direction) / denominator;
    if (t < -ParameterEpsilon || t > 1.0 + ParameterEpsilon)
        return false;

    if (parameter)
        *parameter = std::clamp(t, 0.0, 1.0);

    return true;
}

QString pointToString(const QPointF &point)
{
    return QStringLiteral("(%1; %2)")
        .arg(point.x(), 0, 'f', 1)
        .arg(point.y(), 0, 'f', 1);
}
} // namespace

double distanceSquared(const QPointF &a, const QPointF &b)
{
    const double dx = a.x() - b.x();
    const double dy = a.y() - b.y();
    return dx * dx + dy * dy;
}

IntersectionResult intersectSegments(const QPointF &a,
                                     const QPointF &b,
                                     const QPointF &c,
                                     const QPointF &d)
{
    IntersectionResult result;

    const QPointF r = subtract(b, a);
    const QPointF s = subtract(d, c);
    const QPointF qMinusP = subtract(c, a);

    const double rr = lengthSquared(r);
    const double ss = lengthSquared(s);
    const bool firstIsPoint = rr <= Epsilon * Epsilon;
    const bool secondIsPoint = ss <= Epsilon * Epsilon;

    // Обработка вырожденных отрезков (отрезок длины ноль — точка).
    if (firstIsPoint && secondIsPoint)
    {
        if (distanceSquared(a, c) <= Epsilon * Epsilon)
        {
            result.kind = IntersectionKind::Point;
            result.point = (a + c) / 2.0;
            result.firstEndpoint = true;
            result.secondEndpoint = true;
        }
        return result;
    }

    if (firstIsPoint)
    {
        double u = 0.0;
        if (pointOnSegment(a, c, d, &u))
        {
            result.kind = IntersectionKind::Point;
            result.point = a;
            result.firstEndpoint = true;
            result.secondEndpoint = isEndpointParameter(u);
        }
        return result;
    }

    if (secondIsPoint)
    {
        double t = 0.0;
        if (pointOnSegment(c, a, b, &t))
        {
            result.kind = IntersectionKind::Point;
            result.point = c;
            result.firstEndpoint = isEndpointParameter(t);
            result.secondEndpoint = true;
        }
        return result;
    }

    const double rxs = cross(r, s);
    const double parallelScale = length(r) * length(s);

    if (almostZero(rxs, parallelScale))
    {
        // Параллельные прямые: проверяем, совпадают ли они.
        const double qpxr = cross(qMinusP, r);
        const double collinearScale = length(qMinusP) * length(r);

        if (!almostZero(qpxr, collinearScale))
        {
            result.kind = IntersectionKind::Parallel;
            return result;
        }

        // Отрезки лежат на одной прямой. Проецируем CD на направление AB.
        const double t0 = dot(subtract(c, a), r) / rr;
        const double t1 = dot(subtract(d, a), r) / rr;
        const double left = std::max(0.0, std::min(t0, t1));
        const double right = std::min(1.0, std::max(t0, t1));

        if (right < left - ParameterEpsilon)
        {
            result.kind = IntersectionKind::CollinearDisjoint;
            return result;
        }

        if (right - left <= ParameterEpsilon)
        {
            const double t = std::clamp((left + right) / 2.0, 0.0, 1.0);
            const QPointF intersection = a + r * t;
            const double u = dot(subtract(intersection, c), s) / ss;

            result.kind = IntersectionKind::Point;
            result.point = intersection;
            result.firstEndpoint = isEndpointParameter(t);
            result.secondEndpoint = isEndpointParameter(u);
            return result;
        }

        result.kind = IntersectionKind::Overlap;
        result.overlapStart = a + r * left;
        result.overlapEnd = a + r * right;
        return result;
    }

    // Непараллельные прямые. t и u задают положение точки на AB и CD.
    const double t = cross(qMinusP, s) / rxs;
    const double u = cross(qMinusP, r) / rxs;
    const QPointF lineIntersection = a + r * t;

    const bool onFirst = t >= -ParameterEpsilon && t <= 1.0 + ParameterEpsilon;
    const bool onSecond = u >= -ParameterEpsilon && u <= 1.0 + ParameterEpsilon;

    if (!onFirst || !onSecond)
    {
        result.kind = IntersectionKind::LinesIntersectOutside;
        result.point = lineIntersection;
        return result;
    }

    result.kind = IntersectionKind::Point;
    result.point = lineIntersection;
    result.firstEndpoint = isEndpointParameter(t);
    result.secondEndpoint = isEndpointParameter(u);
    return result;
}

QString describeIntersection(const IntersectionResult &result)
{
    switch (result.kind)
    {
    case IntersectionKind::Point:
    {
        QString description = QStringLiteral("Точка пересечения: P = %1. ")
                                  .arg(pointToString(result.point));

        if (result.firstEndpoint && result.secondEndpoint)
            description += QStringLiteral("Это общий конец обоих отрезков.");
        else if (result.firstEndpoint)
            description += QStringLiteral("Пересечение происходит на конце отрезка AB.");
        else if (result.secondEndpoint)
            description += QStringLiteral("Пересечение происходит на конце отрезка CD.");
        else
            description += QStringLiteral("Отрезки пересекаются внутри обоих отрезков.");

        return description;
    }

    case IntersectionKind::Overlap:
        return QStringLiteral("Наложение: отрезки лежат на одной прямой. Общая часть: %1 — %2.")
            .arg(pointToString(result.overlapStart), pointToString(result.overlapEnd));

    case IntersectionKind::Parallel:
        return QStringLiteral("Отрезки параллельны: они лежат на разных прямых и не пересекаются.");

    case IntersectionKind::CollinearDisjoint:
        return QStringLiteral("Отрезки лежат на одной прямой, но не имеют общих точек.");

    case IntersectionKind::LinesIntersectOutside:
        return QStringLiteral("Продолжения прямых пересекаются в точке %1, но сама точка не принадлежит обоим отрезкам.")
            .arg(pointToString(result.point));

    case IntersectionKind::NoIntersection:
        return QStringLiteral("Отрезки не пересекаются.");
    }

    return QStringLiteral("Не удалось определить пересечение.");
}
