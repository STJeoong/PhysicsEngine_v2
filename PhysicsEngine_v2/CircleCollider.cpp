#include "pch.h"
#include "CircleCollider.h"


#pragma region public
CircleCollider::CircleCollider(Object* obj, const CircleDef& def) : Collider(obj)
{
	_bounciness = std::clamp(def.bounciness, 0.0f, 10000.0f);
	_bouncinessThreshold = std::clamp(def.bouncinessThreshold, 0.0f, 10000.0f);
	_density = std::max(def.density, 0.0f);
	_friction = std::clamp(def.friction, 0.0f, 10000.0f);
	_isTrigger = def.isTrigger;
	_offset = def.offset;
	_radius = std::max(def.radius, 0.001f);
	if (_isTrigger)
		_density = 0.0f;

	// compute mass data
	_mass = _density * PI * _radius * _radius;
	_inertia = _mass * _radius * _radius * 0.5f;
}
Vec2 CircleCollider::supportPoint(const Vec2& v) const
{
	Vec2 center = this->toWorld({});
	Vec2 normalV = v.normalized();

	return center + normalV * _radius;
}
bool CircleCollider::isPerpendicularToEdge(const Vec2& v) const { return false; }
constexpr bool CircleCollider::isCircle() const { return true; }
uint8_t CircleCollider::edgeIdx(const Vec2& v) const { return 0; }
uint8_t CircleCollider::pointIdx(const Vec2& v) const { return 0; }
Vec2 CircleCollider::point(uint8_t idx) const { return {}; }
int CircleCollider::pointCount() const { return 0; }
std::pair<float, float> CircleCollider::project(const Vec2& axis) const
{
	float val = Vec2::dot(axis, this->toWorld({}));

	return { val - _radius, val + _radius };
}
#pragma endregion




#pragma region private
void CircleCollider::update()
{
	// update AABB
	Vec2 center = this->toWorld({});
	Vec2 v(_radius, _radius);

	_aabb = { center - v, center + v };
}
#pragma endregion