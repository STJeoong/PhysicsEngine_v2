#include "pch.h"
#include "World.h"
#include "Object.h"


#pragma region public
World::~World()
{
	for (Object* obj : _objs)
		delete obj;
}
void World::add(Object* obj)
{
	_objs.push_back(obj);
}
void World::remove(Object* obj)
{
	auto it = std::find(_objs.begin(), _objs.end(), obj);
	if (it == _objs.end())
		throw std::runtime_error("you try to remove non-existent object");
	_objs.erase(it);
}
void World::update(float dt, int vIter, int pIter)
{

	this->integrateVelocity(dt);
	for (int i = 0; i < vIter; ++i)
		;
	for (int i = 0; i < pIter; ++i)
		;
}
void World::gravity(const Vec2& newGravity) { _gravity = newGravity; }
#pragma endregion





#pragma region private
void World::integrateVelocity(float dt)
{
	for (Object* obj : _objs)
		if (obj->type() == ObjectType::DYNAMIC)
		{
			float gScale = obj->_gravityScale;
			const Vec2& force = obj->_force;
			obj->_linearVelocity.x += force.x * obj->_invMass + _gravity.x * gScale;
			obj->_linearVelocity.y += force.y * obj->_invMass + _gravity.y * gScale;
			obj->_angularVelocity += obj->_torque * obj->_invInertia;

			obj->_force = {};
			obj->_torque = 0.0f;
		}
}
#pragma endregion