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
	for (auto it = _collisions.begin(); it != _collisions.end();)
	{
		it = std::find_if(it, _collisions.end(),
			[collider](auto& p) { return p._colliderA == collider || p._colliderB == collider; });
		if (it == _collisions.end())
			break;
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
	if (!_bvh.move(collider->node(), sweepAABB, displacement))
		return;
	auto it = std::find(_queryNodes.begin(), _queryNodes.end(), collider->node());
	if (it == _queryNodes.end())
		_queryNodes.push_back(collider->node());
}
void World::update(float dt, int vIter, int pIter)
{
	std::erase_if(_objs, [dt](auto& obj) { if (obj != nullptr && obj->active()) obj->update(dt); return obj == nullptr; });
	
	this->updateCollisions();

	/*this->integrateVelocity(dt);
	for (auto& c : _collisions)
		if (!c.isInvalid())
			c.init();
	for (int i = 0; i < vIter; ++i)
		for (auto& c : _collisions)
			if (!c.isInvalid())
				c.solveVelocityConstraint();
	this->integratePosition(dt);*/
	for (int i = 0; i < pIter; ++i)
		for (auto& c : _collisions)
			if (!c.isInvalid())
				c.solvePositionConstraint();
}
#pragma endregion





#pragma region private
void World::updateCollisions()
{
	static int cnt = 0;
	++cnt;

	_newPairs.clear();
	_bvh.makeCandidates(_queryNodes, _newPairs);
	_queryNodes.clear();

	// prune old collisions
	if (cnt > 200 && !_collisions.empty())
		int a = 1;
	std::erase_if(_collisions, [](auto& c) { c.update(); return c.isInvalid(); });

	// import new collisions
	for (auto& p : _newPairs)
	{
		if (p.first == nullptr || p.second == nullptr)
			continue;
		Collision c(p.first->collider(), p.second->collider());
		if (c.isInvalid())
			continue;
		_collisions.push_back(c);
	}
}
void World::integrateVelocity(float dt)
{
	for (Object* obj : _objs)
		if (obj->type() == BodyType::DYNAMIC)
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
	{
		obj->_pos += obj->_linearV * dt;
		obj->_rot += obj->_angularV * dt;
	}
}
#pragma endregion