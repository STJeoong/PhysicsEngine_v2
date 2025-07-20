#include "pch.h"
#include "Mat22W.h"
#include "Vec2W.h"

Mat22W::Mat22W(FloatW radian) : _c(cos_ps(radian.p)), _s(sin_ps(radian.p)) {}
Vec2W Mat22W::operator*(const Vec2W& v) const
{
	return Vec2W(_c * v.x - _s * v.y, _s * v.x + _c * v.y);
}