#include "pch.h"
#include "World.h"
#include "Object.h"
#include "Collider.h"

#pragma region public
World::World(int threadCount) : _threadCnt(threadCount)
{
	for (int i = 0; i < threadCount; ++i)
		_workers.push_back(std::thread([this]() { this->tMain(); }));
}
World::~World()
{
	for (Object* obj : _objs)
		delete obj;

	_running = false;
	_qCV.notify_all();
	for (auto& t : _workers)
		t.join();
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
	
	// TODO : remove body from island (or remove island)
}
void World::update(float dt, int vIter, int pIter)
{
	std::erase_if(_objs, [dt](auto& obj) { if (obj != nullptr && obj->active()) obj->update(dt); return obj == nullptr; });
	
	this->updateCollisions();

	this->integrateVelocity(dt);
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
}
#pragma endregion





#pragma region private
void World::updateCollisions()
{
	_newPairs.clear();
	_bvh.makeCandidates(_queryNodes, _newPairs);
	_queryNodes.clear();

	for (auto& p : _newPairs)
		_collisions.push_back({p.first->collider(), p.second->collider()});

	for (int i = 0; i < _threadCnt; ++i)
		_q.push(i);
	_cnt = _threadCnt;
	_qCV.notify_all();
	std::unique_lock<std::mutex> lock(_cntMtx);
	_cntCV.wait(lock, [this]() { return _cnt == 0; });

	std::erase_if(_collisions, [this](auto& c)
		{
			if (!c.isInvalid())
				c.callEvent();
			return c.isInvalid();
		});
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
			[collider](auto& c) { return c._colliderA == collider || c._colliderB == collider; });
		if (it == _collisions.end())
			break;
		it->invalidate();
		// TODO : remove collision from island
		++it;
	}
}
void World::move(Collider* collider)
{
	_bvh.move(collider);
	_queryNodes.push_back(collider->node());
}
void World::tMain()
{
	int mod;

	while (_running)
	{
		{
			std::unique_lock<std::mutex> lock(_qMtx);
			_qCV.wait(lock, [this]() { return !_q.empty() || !_running; });
			if (!_running)
				return;
			mod = _q.front();
			_q.pop();
		}

		for (int i = mod; i < _collisions.size(); i += _threadCnt)
			if (!_collisions[i].isInvalid())
			{
				if (_collisions[i].narrowPhase())
				{
					switch (_collisions[i]._evt)
					{
					case CollisionEvtType::ENTER: _collisions[i]._evt = CollisionEvtType::STAY; break;
					case CollisionEvtType::NONE: _collisions[i]._evt = CollisionEvtType::ENTER; break;
					}
				}
				else
				{
					switch (_collisions[i]._evt)
					{
					case CollisionEvtType::ENTER:
					case CollisionEvtType::STAY: _collisions[i]._evt = CollisionEvtType::EXIT; break;
					case CollisionEvtType::NONE: _collisions[i]._colliderA = _collisions[i]._colliderB = nullptr; break;
					}
				}
			}

		{
			std::lock_guard<std::mutex> lock(_cntMtx);
			--_cnt;
			if (_cnt == 0)
				_cntCV.notify_one();
		}
	}
}
#pragma endregion