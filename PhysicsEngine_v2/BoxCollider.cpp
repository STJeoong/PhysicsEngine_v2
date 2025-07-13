#include "pch.h"
#include "BoxCollider.h"
#include "Mat22.h"
#include "Object.h"


#pragma region public
BoxCollider::BoxCollider(Object* obj, const BoxDef& def) : Collider(obj)
{
	_bounciness = std::clamp(def.bounciness, 0.0f, 10000.0f);
	_bouncinessThreshold = std::clamp(def.bouncinessThreshold, 0.0f, 10000.0f);
	_density = std::max(def.density, 0.0f);
	_friction = std::clamp(def.friction, 0.0f, 10000.0f);
	_isTrigger = def.isTrigger;
	_offset = def.offset;
	_halfSize = def.halfSize;
	_halfSize.x = std::max(_halfSize.x, 0.001f);
	_halfSize.y = std::max(_halfSize.y, 0.001f);
	if (_isTrigger)
		_density = 0.0f;

	//compute mass data
	Vec2 fullSize = _halfSize * 2.0f;
	_mass = _density * fullSize.x * fullSize.y;
	_inertia = _mass * fullSize.squaredLen() / 12.0f;
}
Vec2 BoxCollider::supportPoint(const Vec2& v) const
{
	float maxVal = Vec2::dot(v, _points[0]);
	int maxIdx = 0;
	for (int i = 1; i < 4; ++i)
	{
		float val = Vec2::dot(v, _points[i]);
		if (val > maxVal)
		{
			maxVal = val;
			maxIdx = i;
		}
	}
	return _points[maxIdx];
}
bool BoxCollider::isPerpendicularToEdge(const Vec2& v) const
{
	Mat22 rot(-_attachedObj.rot());
	Vec2 rotated = rot * v;
	float v1 = Vec2::dot(Vec2(1.0f, 0.0f), rotated);
	float v2 = Vec2::dot(Vec2(0.0f, 1.0f), rotated);

	return std::abs(v1) < EPSILON || std::abs(v2) < EPSILON;
}
constexpr bool BoxCollider::isCircle() const { return false; }
uint8_t BoxCollider::edgeIdx(const Vec2& v) const
{
	static Vec2 vec[4] = { {1.0f,0.0f}, {0.0f, -1.0f}, {-1.0f, 0.0f}, {0.0f, 1.0f} };
	Vec2 rotatedV = Mat22(-_attachedObj.rot()) * v;
	float maxVal = -1.0f;
	uint8_t ret = 0;

	for (int i = 0; i < 4; ++i)
	{
		float val = Vec2::dot(vec[i], rotatedV);
		if (val > maxVal)
		{
			maxVal = val;
			ret = i;
		}
	}
	return ret;
}
uint8_t BoxCollider::pointIdx(const Vec2& v) const
{
	float maxVal = Vec2::dot(v, _points[0]);
	uint8_t maxIdx = 0;
	for (int i = 1; i < 4; ++i)
	{
		float val = Vec2::dot(v, _points[i]);
		if (val > maxVal)
		{
			maxVal = val;
			maxIdx = i;
		}
	}
	return maxIdx;
}
Vec2 BoxCollider::point(uint8_t idx) const { return _points[idx]; }
int BoxCollider::pointCount() const { return 4; }
std::pair<float, float> BoxCollider::project(const Vec2& axis) const
{
	float lo, hi;

	lo = hi = Vec2::dot(axis, _points[0]);
	for (int i = 1; i < 4; ++i)
	{
		float val = Vec2::dot(axis, _points[i]);
		if (val < lo)
			lo = val;
		if (val > hi)
			hi = val;
	}
	return { lo, hi };
}
#pragma endregion




#pragma region private
void BoxCollider::update()
{
	// update points
	Mat22 rot(_attachedObj.rot()); // TODO : rot을 애초에 Mat22로 가지고 있을까?

	_points[0] = _offset + _halfSize;
	_points[1] = _offset + Vec2(_halfSize.x, -_halfSize.y);
	_points[2] = _offset + _halfSize * -1.0f;
	_points[3] = _offset + Vec2(-_halfSize.x, _halfSize.y);
	for (int i = 0; i < 4; ++i)
		_points[i] = _attachedObj.pos() + rot * _points[i];

	// update AABB
	Vec2 lo = _points[0], hi = _points[0];

	for (int i = 1; i < 4; ++i)
	{
		lo.x = std::min(lo.x, _points[i].x);
		lo.y = std::min(lo.y, _points[i].y);
		hi.x = std::max(hi.x, _points[i].x);
		hi.y = std::max(hi.y, _points[i].y);
	}
	_aabb = AABB(lo, hi);
}
#pragma endregion