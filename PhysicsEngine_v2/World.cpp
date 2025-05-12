#include "pch.h"
#include "World.h"
#include "Body.h"


#pragma region public
World::~World()
{
	for (Body* body : _bodies)
		delete body;
}
void World::add(Body* body)
{
	_bodies.push_back(body);
}
void World::remove(Body* body)
{
	auto it = std::find(_bodies.begin(), _bodies.end(), body);
	if (it == _bodies.end())
		throw std::runtime_error("you try to remove non-existent object");
	delete body;
	_bodies.erase(it);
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
	for (Body* body : _bodies)
		if (body->type() == BodyType::DYNAMIC)
		{
			float gScale = body->_gravityScale;
			const Vec2& force = body->_force;
			body->_linearVelocity.x += force.x * body->_invMass + _gravity.x * gScale;
			body->_linearVelocity.y += force.y * body->_invMass + _gravity.y * gScale;
			body->_angularVelocity += body->_torque * body->_invInertia;

			body->_force = {};
			body->_torque = 0.0f;
		}
}
#pragma endregion