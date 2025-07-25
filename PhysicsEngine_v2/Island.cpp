#include "pch.h"
#include "Island.h"
#include "Object.h"
#include "CollisionW.h"

#pragma region public
void Island::update(const Vec2& gravity, float dt, int subStep)
{
	ZoneScoped;
	static const float MAX_CONTACT_HERTZ = 30.0f;
	float contactHertz = std::min(MAX_CONTACT_HERTZ, 0.125f / dt);

	/*for (auto& c : _collisions)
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
		for (auto& c : _collisions)
			if (!c.isInvalid())
				c.solve(dt, false);
		for (auto& c : _collisions)
			if (!c.isInvalid())
				c.applyBounciness();
	}
	return;*/

	{
		ZoneScopedN("presolve");
		for (auto& c : _collisions)
			if (!c.isInvalid())
				c.preSolve(dt, contactHertz);
	}
	this->groupByColor(dt, contactHertz);
	
	for (int i = 0; i < subStep; ++i)
	{
		{
			ZoneScopedN("integrate velocity");
			this->integrateVelocity(gravity, dt);
		}
		// warm start
		{
			ZoneScopedN("warm start");
			for (auto& c : _collisionWs)
				c.warmStart();
		}
		for (auto& c : _overflows)
			if (!c->isInvalid())
				c->warmStart();
	
		// solve
		{
			ZoneScopedN("solve");
			for (auto& c : _collisionWs)
				c.solve(dt, true);
		}
		for (auto& c : _overflows)
			if (!c->isInvalid())
				c->solve(dt, true);
	
	
		{
			ZoneScopedN("integrate position");
			this->integratePosition(dt);
		}
	
		// update information
		{
			ZoneScopedN("update information");
			for (auto& c : _collisionWs)
				c.update();
		}
		for (auto& c : _overflows)
			if (!c->isInvalid())
				c->update();
	
		// relaxation
		{
			ZoneScopedN("relaxation");
			for (auto& c : _collisionWs)
				c.solve(dt, false);
		}
		for (auto& c : _overflows)
			if (!c->isInvalid())
				c->solve(dt, false);
	
		// apply bounciness
		{
			ZoneScopedN("apply bounciness");
			for (auto& c : _collisionWs)
				c.applyBounciness();
		}
		for (auto& c : _overflows)
			if (!c->isInvalid())
				c->applyBounciness();
	}
	{
		ZoneScopedN("store impulse");
		for (auto& c : _collisionWs)
			c.storeImpulse();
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
void Island::groupByColor(float dt, float hertz)
{
	ZoneScoped;
	for (int i = 0; i < MAX_COLOR; ++i)
		_tmpCW[i] = {};
	_collisionWs.clear();
	_collisionWs.reserve(_collisions.size() / WIDE_WIDTH + WIDE_WIDTH);
	_overflows.clear();
	

	for (auto& c : _collisions)
		if (!c.isInvalid())
		{
			if (c._color == -1)
				_overflows.push_back(&c);
			else
			{
				int8_t color = c._color;
				if (_tmpCW[color].full())
				{
					_collisionWs.push_back(_tmpCW[color]);
					_tmpCW[color] = {};
				}
				_tmpCW[color].push(c, dt, hertz);
			}
		}
	for (int i = 0; i < MAX_COLOR; ++i)
		if (!_tmpCW[i].empty())
			_collisionWs.push_back(_tmpCW[i]);
}
#pragma endregion