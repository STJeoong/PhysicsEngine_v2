#pragma once
#include "FloatW.h"
class Vec2W;
class Mat22W
{
public:
	Mat22W() : _c(set1_ps(1.0f)), _s() {}
	Mat22W(FloatW radian);
	Vec2W operator*(const Vec2W& v) const;
private:
	FloatW _c; // cos
	FloatW _s; // sin
};