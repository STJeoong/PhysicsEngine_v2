#pragma once
#include "Vec2.h"

// ax + by + c = 0
class Line
{
public:
	static Vec2 crossing(const Line& l1, const Line& l2);

public:
	Line(const Vec2& from, const Vec2& to);
	float distanceFrom(const Vec2& p) const;
	float squaredDistanceFrom(const Vec2& p) const;
	bool isPointOnTheLine(const Vec2& p) const;
	Vec2 project(const Vec2& p) const;
	Line normalLine(const Vec2& p) const;
	bool isAbove(const Vec2& p, float tolerance) const;
private:
	Vec2 _pass;
	float _a{};
	float _b{};
	float _c{};
};