#pragma once

class Vec2
{
	friend class Mat22;
public:
	static float dot(const Vec2& a, const Vec2& b);
	static float cross(const Vec2& a, const Vec2& b);
	static Vec2 cross(const Vec2& v, float z);
	static Vec2 cross(float z, const Vec2& v);
	static const Vec2 X;
	static const Vec2 Y;

public:
	Vec2() : x(_v[0]), y(_v[1]) {}
	Vec2(float v[2]);
	Vec2(const Vec2& other);
	Vec2& operator=(const Vec2& other);
	Vec2(float x, float y);
	float len() const;
	float squaredLen() const;
	void normalize();
	Vec2 normalized() const;
	Vec2 operator*(float val) const;
	Vec2& operator*=(float val);
	Vec2 operator/(float val) const;
	Vec2& operator/=(float val);
	Vec2 operator+(const Vec2& obj) const;
	Vec2 operator-(const Vec2& obj) const;
	Vec2& operator+=(const Vec2& obj);
	Vec2& operator-=(const Vec2& obj);
	bool operator==(const Vec2& obj) const;

	float& x;
	float& y;
private:
	float _v[2] = {};
};

Vec2 operator*(float val, const Vec2& v);