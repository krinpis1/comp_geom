#ifndef GEOMETRY_H
#define GEOMETRY_H

#include <QPointF>
#include <QString>

enum class IntersectionKind
{
    NoIntersection,
    Parallel,
    CollinearDisjoint,
    Point,
    Overlap,
    LinesIntersectOutside
};

struct IntersectionResult
{
    IntersectionKind kind = IntersectionKind::NoIntersection;

    // Для единственной точки пересечения.
    QPointF point;

    // Для случая наложения: концы общей части отрезков.
    QPointF overlapStart;
    QPointF overlapEnd;

    // Лежит ли точка пересечения на конце соответствующего отрезка.
    bool firstEndpoint = false;  // Отрезок AB
    bool secondEndpoint = false; // Отрезок CD
};

IntersectionResult intersectSegments(const QPointF &a,
                                     const QPointF &b,
                                     const QPointF &c,
                                     const QPointF &d);

QString describeIntersection(const IntersectionResult &result);

double distanceSquared(const QPointF &a, const QPointF &b);

#endif // GEOMETRY_H
