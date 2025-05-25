#include "pch.h"
#include "CircleCollider.h"

CircleCollider::CircleCollider(Object* obj, const CircleDef& def) : Collider(obj)
{
	_bounciness = std::clamp(def.bounciness, 0.0f, 10000.0f);
	_bouncinessThreshold = std::clamp(def.bouncinessThreshold, 0.0f, 10000.0f);
	_density = std::max(def.density, 0.0f);
	_friction = std::clamp(def.friction, 0.0f, 10000.0f);
	_isTrigger = def.isTrigger;
	_offset = def.offset;
	_radius = std::max(def.radius, 0.1f);
	if (_isTrigger)
		_density = 0.0f;

	// compute mass data
	_mass = _density * PI * _radius * _radius;
	_inertia = _mass * _radius * _radius * 0.5f;
}