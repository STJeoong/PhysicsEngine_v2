#include "pch.h"
#include "Island.h"
#include "Object.h"
#include <iostream>
#include <format>
#pragma region public
void Island::update(const Vec2& gravity, float dt, int subStep)
{
	static const float MAX_CONTACT_HERTZ = 30.0f;
	float contactHertz = std::min(MAX_CONTACT_HERTZ, 0.125f / dt);

	for (auto& c : _collisions)
		if (!c.isInvalid())
			c.preSolve(dt, contactHertz);
	for (int i = 0; i < subStep; ++i)
	{
		this->integrateVelocity(gravity, dt);
		for (auto& c : _collisions)
			if (!c.isInvalid())
				c.warmStart();
		for (auto& c : _collisions)
			if (!c.isInvalid())
				c.solve(dt, true);
		this->integratePosition(dt);
		for (auto& c : _collisions)
			if (!c.isInvalid())
				c.update();
		// relaxation
		for (auto& c : _collisions)
			if (!c.isInvalid())
				c.solve(dt, false);
		for (auto& c : _collisions)
			if (!c.isInvalid())
				c.applyBounciness();
	}
}
#pragma endregion




#pragma region private
void Island::integrateVelocity(const Vec2& gravity, float dt)
{
	for (Object* obj : _objs)
		if (obj->type() == BodyType::DYNAMIC)
		{
			float gScale = obj->_gravityScale;
			obj->_linearV += (obj->_force * obj->_invM + gravity * gScale) * dt;
			obj->_angularV += obj->_torque * obj->_invI * dt;

			obj->_force = {};
			obj->_torque = 0.0f;
		}
}
void Island::integratePosition(float dt)
{
	for (Object* obj : _objs)
	{
		obj->_pos += obj->_linearV * dt;
		obj->_rot += obj->_angularV * dt;
	}
}
#pragma endregion