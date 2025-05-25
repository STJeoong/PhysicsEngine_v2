#include "pch.h"
#include "BoxCollider.h"

BoxCollider::BoxCollider(Object* obj, const BoxDef& def) : Collider(obj)
{
	_bounciness = std::clamp(def.bounciness, 0.0f, 10000.0f);
	_bouncinessThreshold = std::clamp(def.bouncinessThreshold, 0.0f, 10000.0f);
	_density = std::max(def.density, 0.0f);
	_friction = std::clamp(def.friction, 0.0f, 10000.0f);
	_isTrigger = def.isTrigger;
	_offset = def.offset;
	_fullSize = def.fullSize;
	_fullSize.x = std::max(_fullSize.x, 0.1f);
	_fullSize.y = std::max(_fullSize.y, 0.1f);
	if (_isTrigger)
		_density = 0.0f;

	//compute mass data
	_mass = _density * _fullSize.x * _fullSize.y;
	_inertia = _mass * _fullSize.squaredLen() / 12.0f;
}