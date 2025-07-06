#pragma once
#include "Vec2.h"

// ax + by + c = 0
class Line
{
public:
	Line(const Vec2& a, const Vec2& b);
	float distanceFrom(const Vec2& p) const;
	float squaredDistanceFrom(const Vec2& p) const;
	bool isPointOnTheLine(const Vec2& p) const;
private:
	Vec2 _pass;
	float _a{};
	float _b{};
	float _c{};
};