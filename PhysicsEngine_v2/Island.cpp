#include "pch.h"
#include "Island.h"
#include "Object.h"
#include <iostream>
#include <format>
#pragma region public
void Island::update(const Vec2& gravity, float dt, int vIter, int pIter)
{
	this->integrateVelocity(gravity, dt);
	for (auto& c : _collisions)
		if (!c.isInvalid())
			c.preSolve();
	for (int i = 0; i < vIter; ++i)
		for (auto& c : _collisions)
			if (!c.isInvalid())
				c.solveVelocityConstraint();
	this->integratePosition(dt);
	for (int i = 0; i < pIter; ++i)
		for (auto& c : _collisions)
			if (!c.isInvalid())
				c.solvePositionConstraint();

	// TODO
	if (_split)
		;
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