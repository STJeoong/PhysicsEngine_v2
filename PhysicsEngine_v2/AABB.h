#pragma once
#include "Vec2.h"

class AABB
{
public:
	AABB() {}
	AABB(const Vec2& lo, const Vec2& hi);
	float perimeter() const; 
	bool contains(const AABB& obj) const;
	bool overlaps(const AABB& obj) const;
	AABB operator+(const AABB& obj) const;
	AABB& operator+=(const Vec2& v);
	AABB operator+(const Vec2& v) const; 
	AABB& operator-=(const Vec2& v);
	AABB operator-(const Vec2& v) const;
	const Vec2& lo() const;
	const Vec2& hi() const;
	void lo(const Vec2& newLow);
	void hi(const Vec2& newHigh);
private:
	Vec2 _lo;
	Vec2 _hi;
};