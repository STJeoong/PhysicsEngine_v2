#include "pch.h"
#include "World.h"
#include "Object.h"
#include "Collider.h"

#pragma region public
World::~World()
{
	for (Object* obj : _objs)
		delete obj;
}
void World::add(Object* obj)
{
	for (Collider* collider : obj->_colliders)
		this->add(collider);
	_objs.push_back(obj);
	obj->_world = this;
}
void World::remove(Object* obj)
{
	auto it = std::find(_objs.begin(), _objs.end(), obj);
	if (it == _objs.end())
		throw std::runtime_error("you try to remove non-existent object");

	for (Collider* collider : obj->_colliders)
		this->remove(collider);
	obj->_world = nullptr;
	_deletedObjs.push(obj);
	(*it) = nullptr;
}
void World::add(Collider* collider)
{
	BVHNode* node = _bvh.insert(collider);
	collider->_node = node;
	_queryNodes.push_back(node);
}
void World::remove(Collider* collider)
{
	auto it = std::find(_queryNodes.begin(), _queryNodes.end(), collider->_node);
	if (it != _queryNodes.end())
		_queryNodes.erase(it);
	_bvh.remove(collider->_node);
	collider->_node = nullptr;

	// invoke exit event
	for (auto it = _oldPairs.begin(); it != _oldPairs.end();)
	{
		it = std::find_if(it, _oldPairs.end(),
			[collider](auto& p) { return p.first->collider() == collider || p.second->collider() == collider; });
		if (it == _oldPairs.end())
			break;
		Collider* colliderA = (*it).first->collider();
		Collider* colliderB = (*it).second->collider();
		Object& objA = colliderA->_attachedObj;
		Object& objB = colliderB->_attachedObj;
		// TODO
		//objA.onTriggerExit(colliderA, colliderB);
		//objB.onTriggerExit(colliderB, colliderA);
		(*it).first = (*it).second = nullptr;
		++it;
	}
	// delete related pairs from newPairs
	if (_newPairs.empty())
		return;
	_newPairs.erase(std::remove_if(_newPairs.begin(), _newPairs.end(),
		[collider](auto& p) { return p.first->collider() == collider || p.second->collider() == collider; }), _newPairs.end());
}
void World::move(Collider* collider)
{
}
void World::update(float dt, int vIter, int pIter)
{
	for (Object* obj : _objs)
		if (obj != nullptr && obj->active())
			obj->update(dt);
	this->integrateVelocity(dt);
	for (int i = 0; i < vIter; ++i)
		;
	for (int i = 0; i < pIter; ++i)
		;


	if (!_deletedObjs.empty())
		_objs.erase(std::remove(_objs.begin(), _objs.end(), nullptr), _objs.end());
	while (!_deletedObjs.empty())
	{
		delete _deletedObjs.front();
		_deletedObjs.pop();
	}
}
void World::gravity(const Vec2& newGravity) { _gravity = newGravity; }
#pragma endregion





#pragma region private
void World::integrateVelocity(float dt)
{
	for (Object* obj : _objs)
		if (obj->type() == BodyType::DYNAMIC)
		{
			float gScale = obj->_gravityScale;
			const Vec2& force = obj->_force;
			obj->_linearVelocity.x += force.x * obj->_invM + _gravity.x * gScale;
			obj->_linearVelocity.y += force.y * obj->_invM + _gravity.y * gScale;
			obj->_angularVelocity += obj->_torque * obj->_invI;

			obj->_force = {};
			obj->_torque = 0.0f;
		}
}
#pragma endregion