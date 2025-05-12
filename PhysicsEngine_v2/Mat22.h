#pragma once
class Vec2;
class Mat22
{
public:
	Mat22();
	Mat22(float radian);
	Mat22 transpose() const;
	Vec2 operator*(const Vec2& obj) const;
	Mat22 operator*(const Mat22& obj) const;
	Mat22& operator*=(const Mat22& obj);
	float radian() const { return _radian; }
	void radian(float newRadian);
private:
	float _m[2][2] = {};
	float _radian = 0.0f;
};