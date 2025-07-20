#pragma once
#include "FloatW.h"
class Vec2W
{
public:
	static FloatW dot(const Vec2W& v1, const Vec2W& v2);
	static FloatW cross(const Vec2W& v1, const Vec2W& v2);
	static Vec2W cross(const Vec2W& v, const FloatW& z);
	static Vec2W cross(const FloatW& z, const Vec2W& v);

public:
	Vec2W() = default;
	Vec2W(FloatW x, FloatW y) : x(x), y(y) {}
	Vec2W operator+(const Vec2W& other) const;
	Vec2W& operator+=(const Vec2W& other);
	Vec2W operator-(const Vec2W& other) const;
	Vec2W& operator-=(const Vec2W& other);
	Vec2W operator*(FloatW f) const;
	Vec2W& operator*=(FloatW f);
	Vec2W operator/(FloatW f) const;
	Vec2W& operator/=(FloatW f);

	FloatW x;
	FloatW y;
};

Vec2W operator*(FloatW f, const Vec2W& v);