#pragma once
class Vec2;
class Mat22
{
public:
	Mat22() = default;
	Mat22(float radian);
	Mat22 transpose() const;
	Vec2 operator*(const Vec2& v) const;
	Mat22 operator*(const Mat22& other) const;
	Mat22& operator*=(const Mat22& other);
	float radian() const { return _radian; }
	void radian(float newRadian);
private:
	float _c = 1.0f;
	float _s = 0.0f;
	float _radian = 0.0f;
};