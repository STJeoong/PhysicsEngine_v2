#include "pch.h"
#include "Vec2.h"
#include "Mat22.h"

#pragma region public static
float Vec2::dot(const Vec2& a, const Vec2& b) { return a.x * b.x + a.y * b.y; }
float Vec2::cross(const Vec2& a, const Vec2& b) { return a.x * b.y - a.y * b.x; }
Vec2 Vec2::cross(const Vec2& v, float z) { return { v.y * z, v.x * z * -1 }; }
Vec2 Vec2::cross(float z, const Vec2& v) { return { v.y * z * -1, v.x * z }; }
#pragma endregion


#pragma region public
Vec2 operator*(float val, const Vec2& v) { return v * val; }
Vec2::Vec2(float v[2]) : x(_v[0]), y(_v[1])
{
	for (int i = 0; i < 2; ++i)
		_v[i] = v[i];
}
Vec2::Vec2(const Vec2& other) : x(_v[0]), y(_v[1])
{
	for (int i = 0; i < 2; ++i)
		_v[i] = other._v[i];
}
Vec2& Vec2::operator=(const Vec2& other)
{
	for (int i = 0; i < 2; ++i)
		_v[i] = other._v[i];
	return *this;
}
Vec2::Vec2(float x, float y) : x(_v[0]), y(_v[1]) { _v[0] = x; _v[1] = y; }
float Vec2::len() const { return std::sqrtf(x * x + y * y); }
float Vec2::squaredLen() const { return x * x + y * y; }
void Vec2::normalize() { float length = this->len(); if (length == 0) return; x /= length; y /= length; }
Vec2 Vec2::normalized() const
{
	Vec2 ret = *this;
	ret.normalize();
	return ret;
}
Vec2 Vec2::operator*(float val) const { return { x * val, y * val }; }
Vec2& Vec2::operator*=(float val) { x *= val; y *= val; return *this; }
Vec2 Vec2::operator/(float val) const { return { x / val, y / val }; }
Vec2& Vec2::operator/=(float val) { x /= val; y /= val; return *this; }
Vec2 Vec2::operator+(const Vec2& obj) const { return { x + obj.x, y + obj.y }; }
Vec2 Vec2::operator-(const Vec2& obj) const { return { x - obj.x, y - obj.y }; }
Vec2& Vec2::operator+=(const Vec2& obj) { x += obj.x; y += obj.y; return *this; }
Vec2& Vec2::operator-=(const Vec2& obj) { x -= obj.x; y -= obj.y; return *this; }
bool Vec2::operator==(const Vec2& obj) const { return (*this - obj).squaredLen() <= SQR_EPSILON; }
#pragma endregion

const Vec2 Vec2::X = { 1.0f, 0.0f };
const Vec2 Vec2::Y = { 0.0f, 1.0f };