#include "pch.h"
#include "Mat22.h"
#include "Vec2.h"

#pragma region public
Mat22::Mat22()
{
	_m[0][0] = 1.0f;
	_m[0][1] = 0.0f;
	_m[1][0] = 0.0f;
	_m[1][1] = 1.0f;
}
Mat22::Mat22(float radian)
{
	_radian = radian;
	float c = std::cosf(radian);
	float s = std::sinf(radian);
	_m[0][0] = c; _m[0][1] = -s;
	_m[1][0] = s; _m[1][1] = c;
}
Mat22 Mat22::transpose() const
{
	return Mat22(-_radian);
}
Vec2 Mat22::operator*(const Vec2& obj) const
{
	float v[2] = {};
	for (int i = 0; i < 2; ++i)
		for (int j = 0; j < 2; ++j)
			v[i] += _m[i][j] * obj._v[j];
	return Vec2(v);
}
Mat22 Mat22::operator*(const Mat22& obj) const
{
	return Mat22(_radian + obj._radian);
}
Mat22& Mat22::operator*=(const Mat22& obj)
{
	this->radian(_radian + obj._radian);
	return *this;
}
void Mat22::radian(float newRadian)
{
	_radian = newRadian;
	float c = std::cosf(newRadian);
	float s = std::sinf(newRadian);
	_m[0][0] = c; _m[0][1] = -s;
	_m[1][0] = s; _m[1][1] = c;
}
#pragma endregion

#pragma region private
#pragma endregion