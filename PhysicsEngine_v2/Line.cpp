#include "pch.h"
#include "Line.h"


Line::Line(const Vec2& a, const Vec2& b) : _pass(a)
{
    _a = a.y - b.y;
    _b = b.x - a.x;
    _c = (b.y - a.y) * a.x - (b.x - a.x) * a.y;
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