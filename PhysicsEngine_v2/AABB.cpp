#include "pch.h"
#include "AABB.h"

#pragma region public
AABB::AABB(const Vec2& lo, const Vec2& hi) : _lo(lo), _hi(hi) {}
float AABB::perimeter() const { Vec2 size = _hi - _lo; return 2 * (size.x + size.y); }
bool AABB::contains(const AABB& obj) const
{
	return _lo.x <= obj._lo.x && _lo.y <= obj._lo.y &&
		_hi.x >= obj._hi.x && _hi.y >= obj._hi.y;
}
bool AABB::overlaps(const AABB& obj) const
{
	if (_hi.x < obj._lo.x || _lo.x > obj._hi.x) return false;
	if (_hi.y < obj._lo.y || _lo.y > obj._hi.y) return false;
	return true;
}
AABB AABB::operator+(const AABB& obj) const
{
	Vec2 lo{ std::min(_lo.x, obj._lo.x), std::min(_lo.y, obj._lo.y) };
	Vec2 hi{ std::max(_hi.x, obj._hi.x), std::max(_hi.y, obj._hi.y) };
	return AABB(lo, hi);
}
AABB& AABB::operator+=(const Vec2& v)
{
	if (v.x >= 0.0f) _hi.x += v.x;
	else _lo.x += v.x;
	if (v.y >= 0.0f) _hi.y += v.y;
	else _lo.y += v.y;
	return *this;
}
AABB AABB::operator+(const Vec2& v) const { AABB ret = *this; ret += v; return ret; }
AABB& AABB::operator-=(const Vec2& v) { *this += v * -1.0f; return *this; }
AABB AABB::operator-(const Vec2& v) const { AABB ret = *this; ret -= v; return ret; }
const Vec2& AABB::lo() const { return _lo; }
const Vec2& AABB::hi() const { return _hi; }
void AABB::lo(const Vec2& newLow) { _lo = newLow; }
void AABB::hi(const Vec2& newHigh) { _hi = newHigh; }
#pragma endregion

#pragma region private
#pragma endregion