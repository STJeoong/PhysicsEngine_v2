#include "pch.h"
#include "Line.h"


Vec2 Line::crossing(const Line& l1, const Line& l2)
{
    float denom = l1._a * l2._b - l2._a * l1._b;

    return { (l2._c * l1._b - l1._c * l2._b) / denom,(l2._c * l1._a - l1._c * l2._a) / -denom };
}



Line::Line(const Vec2& from, const Vec2& to) : _pass(from)
{
    _a = from.y - to.y;
    _b = to.x - from.x;
    _c = -(_a * from.x + _b * from.y);
}
float Line::distanceFrom(const Vec2& p) const
{
    return std::abs(_a * p.x + _b * p.y + _c) / std::sqrtf(_a * _a + _b * _b);
}
float Line::squaredDistanceFrom(const Vec2& p) const
{
    float val = _a * p.x + _b * p.y + _c;
    return val * val / (_a * _a + _b * _b);
}
bool Line::isPointOnTheLine(const Vec2& p) const
{
    return std::abs(_a * p.x + _b * p.y + _c) < EPSILON;
}
Vec2 Line::project(const Vec2& p) const
{
    float k = -(_a * p.x + _b * p.y + _c) / (_a * _a + _b * _b);

    return { p.x + _a * k, p.y + _b * k };
}
Line Line::normalLine(const Vec2& p) const
{
    return Line(p, p + Vec2(_a, _b));
}
bool Line::isAbove(const Vec2& p, float tolerance) const
{
    return _a * p.x + _b * p.y + _c > tolerance;
}