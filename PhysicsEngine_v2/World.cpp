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
void World::remove(Object* obj)
{
	auto it = std::find(_objs.begin(), _objs.end(), obj);
	if (it == _objs.end())
		throw std::runtime_error("you try to remove non-existent object");
	
	for (Collider* collider : obj->_colliders)
		this->remove(collider);
	delete obj;
	(*it) = nullptr;
	_isObjRemoved = true;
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
			[collider](auto& p) { return p._colliderA == collider || p._colliderB == collider; });
		if (it == _oldPairs.end())
			break;
		_isOldPairRemoved = true;
		it->invalidate();
		++it;
	}


	// delete related pairs from newPairs
	if (_newPairs.empty())
		return;
	for (auto it = _newPairs.begin(); it != _newPairs.end(); ++it)
	{
		it = std::find_if(it, _newPairs.end(),
			[collider](auto& p)
			{ return (p.first != nullptr && p.second != nullptr) && (p.first->collider() == collider || p.second->collider() == collider); });
		if (it == _newPairs.end())
			break;
		(*it).first = (*it).second = nullptr;
	}
}
void World::move(Collider* collider, const AABB& sweepAABB, const Vec2& displacement)
{
	_bvh.move(collider->node(), sweepAABB, displacement);
	auto it = std::find(_queryNodes.begin(), _queryNodes.end(), collider->node());
	if (it == _queryNodes.end())
		_queryNodes.push_back(collider->node());
}
void World::update(float dt, int vIter, int pIter)
{
	for (Object* obj : _objs)
		if (obj != nullptr && obj->active())
			obj->update(dt);
	
	_newPairs.clear();
	_bvh.makeCandidates(_queryNodes, _newPairs);
	_queryNodes.clear();
	this->pruneOldPairs();
	this->importNewPairs();

	this->integrateVelocity(dt);
	for (auto& c : _oldPairs)
		if (!c.isInvalid())
			c.init();
	for (int i = 0; i < vIter; ++i)
		for (auto& c : _oldPairs)
			if (!c.isInvalid())
				c.solveVelocityConstraint();
	this->integratePosition(dt);
	for (int i = 0; i < pIter; ++i)
		for (auto& c : _oldPairs)
			if (!c.isInvalid())
				c.solvePositionConstraint();

	if (_isObjRemoved)
		std::erase(_objs, nullptr);
	if (_isOldPairRemoved)
		_oldPairs.erase(std::remove_if(_oldPairs.begin(), _oldPairs.end(), [](auto& c) { return c.isInvalid(); }), _oldPairs.end());
	_isObjRemoved = _isOldPairRemoved = false;
}
void World::gravity(const Vec2& newGravity) { _gravity = newGravity; }
#pragma endregion





#pragma region private
void World::pruneOldPairs()
{
	for (auto& c : _oldPairs)
	{
		c.update();
		if (c.isInvalid())
			_isOldPairRemoved = true;
	}
}
void World::importNewPairs()
{
	for (auto& p : _newPairs)
	{
		if (p.first == nullptr || p.second == nullptr)
			continue;
		Collision c(p.first->collider(), p.second->collider());
		if (c.isInvalid())
			continue;
		_oldPairs.push_back(c);
	}
}
void World::integrateVelocity(float dt)
{
	for (Object* obj : _objs)
		if (obj != nullptr && obj->type() == BodyType::DYNAMIC)
		{
			float gScale = obj->_gravityScale;
			obj->_linearV += (obj->_force * obj->_invM + _gravity * gScale) * dt;
			obj->_angularV += obj->_torque * obj->_invI * dt;

			obj->_force = {};
			obj->_torque = 0.0f;
		}
}
void World::integratePosition(float dt)
{
	for (Object* obj : _objs)
		if (obj != nullptr)
		{
			obj->_pos += obj->_linearV * dt;
			obj->_rot += obj->_angularV * dt;
		}
}
#pragma endregion