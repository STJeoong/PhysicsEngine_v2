#include "pch.h"
#include "Mat22.h"
#include "Vec2.h"

#pragma region public
Mat22::Mat22(float radian)
{
	_radian = radian;
	_c = std::cosf(radian);
	_s = std::sinf(radian);
}
Mat22 Mat22::transpose() const
{
	return Mat22(-_radian);
}
Vec2 Mat22::operator*(const Vec2& v) const
{
	return { _c * v.x - _s * v.y, _s * v.x + _c * v.y };
}
Mat22 Mat22::operator*(const Mat22& other) const
{
	return Mat22(_radian + other._radian);
}
Mat22& Mat22::operator*=(const Mat22& other)
{
	this->radian(_radian + other._radian);
	return *this;
}
void Mat22::radian(float newRadian)
{
	_radian = newRadian;
	_c = std::cosf(newRadian);
	_s = std::sinf(newRadian);
}
#pragma endregion

#pragma region private
#pragma endregion