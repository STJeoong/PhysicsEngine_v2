#include "pch.h"
#include "World.h"
#include "Object.h"
#include "Collider.h"

#pragma region public
World::World(int threadCount) : _threadCnt(threadCount),
_islandPool(nullptr, [](Island* i) { i->_isInvalid = i->_maySplit = i->_split = false; i->_objs.clear(); i->_collisions.clear(); })
{
	for (int i = 0; i < threadCount; ++i)
		_workers.push_back(std::thread([this]() { this->tMain(); }));

	_islands.push_back(_islandPool.get());
	_islands.push_back(_islandPool.get());
}
World::~World()
{
	for (Object* obj : _objs)
		delete obj;
	for (Island* island : _islands)
		_islandPool.release(island);

	_running = false;
	_jobCV.notify_all();
	for (auto& t : _workers)
		t.join();
}
void World::remove(Object* obj)
{
	{
		auto it = std::find(_objs.begin(), _objs.end(), obj);
		if (it == _objs.end())
			throw std::runtime_error("you try to remove non-existent object");
		(*it) = nullptr;
	}
	
	// remove body from island (or invalidate island)
	{
		auto it = std::find(_islands.begin(), _islands.end(), obj->_island);
		Island* island = (*it);
		std::vector<Object*>& objs = island->_objs;
		
		if (island != _islands[1])
		{
			objs.erase(std::find(objs.begin(), objs.end(), obj));
			if (objs.empty())
				island->_isInvalid = true;
		}
	}

	for (Collider* collider : obj->_colliders)
		this->remove(collider);
	
	delete obj;
}
void World::update(float dt, int subStep)
{
	ZoneScoped;
	std::erase_if(_objs, [dt](auto& obj) { if (obj != nullptr && obj->active()) obj->update(dt); return obj == nullptr; });
	
	this->updateCollisions();
	this->updateIslands(dt / subStep, subStep);
}
#pragma endregion





#pragma region private
void World::updateCollisions()
{
	ZoneScoped;
	{
		ZoneScopedN("push broad-phase job");
		_newPairs.clear();
		_order = 0;
		std::lock_guard<std::mutex> lock(_jobMtx);
		for (int i = 0; i < _threadCnt; ++i)
			_jobs.push([this, i]() { this->broadPhase(i); });
		_cnt = _threadCnt;
		_jobCV.notify_all();
	}
	{
		std::unique_lock<std::mutex> lock(_cntMtx);
		_cntCV.wait(lock, [this]() { return _cnt == 0; });
	}
	_queryNodes.clear();

	{
		ZoneScopedN("prepare narrow-phase");
		for (auto& p : _newPairs)
			_islands[1]->_collisions.push_back({ p.first->collider(), p.second->collider() });

		_cSum.resize(_islands.size(), 0);
		for (int i = 1; i < _cSum.size(); ++i)
			_cSum[i] = _cSum[i - 1] + (int)_islands[i]->_collisions.size();
	}

	{
		ZoneScopedN("push narrow-phase job");
		std::lock_guard<std::mutex> lock(_jobMtx);
		for (int i = 0; i < _threadCnt; ++i)
			_jobs.push([this, i]() { this->narrowPhase(i); });
		_cnt = _threadCnt;
		_jobCV.notify_all();
	}
	{
		std::unique_lock<std::mutex> lock(_cntMtx);
		_cntCV.wait(lock, [this]() { return _cnt == 0; });
	}


	{
		ZoneScopedN("delete invalid collisions from island");
		for (auto it = _islands.begin() + 2; it != _islands.end(); ++it)
		{
			auto& island = *it;
			std::vector<Collision>& collisions = island->_collisions;
			int cnt = std::erase_if(collisions, [](auto& c)
				{
					if (!c.isInvalid())
						c.callEvent();
					return c.isInvalid();
				});
			if (!island->_isInvalid && cnt > 0)
			{
				island->_maySplit = true;
				_splitIsland.push({ (int)island->_objs.size(), island->_id, island });
			}
		}
	}

	{
		ZoneScopedN("import collisions to island and merge");
		std::erase_if(_islands[1]->_collisions, [this](auto& c)
			{
				if (!c.isInvalid())
				{
					c.callEvent();
					if (!c.isInvalid() && !c._isTrigger)
					{
						Object& objA = c._colliderA->attachedObj();
						Object& objB = c._colliderB->attachedObj();
						Island* islandA = objA._island;
						Island* islandB = objB._island;
						bool isStaticA = objA.type() == BodyType::STATIC;
						bool isStaticB = objB.type() == BodyType::STATIC;
						std::vector<Object*>& objsA = islandA->_objs;
						std::vector<Object*>& objsB = islandB->_objs;
						std::vector<Collision>& collisionsA = islandA->_collisions;
						std::vector<Collision>& collisionsB = islandB->_collisions;

						if (islandA == islandB || isStaticA || isStaticB)
						{
							if (islandA == islandB || isStaticB)
								collisionsA.push_back(c);
							else
								collisionsB.push_back(c);
						}
						else
						{
							// merge island. (둘 중 하나라도 maySplit이면 합쳐진 island는 maySplit)
							if (objsA.size() >= objsB.size())
							{
								objsA.reserve(objsA.size() + objsB.size());
								collisionsA.reserve(collisionsA.size() + collisionsB.size() + 1);
								for (auto& obj : objsB)
								{
									obj->_island = islandA;
									objsA.push_back(obj);
								}
								for (auto& collision : collisionsB)
									collisionsA.push_back(collision);
								collisionsA.push_back(c);
								islandA->_maySplit = islandA->_maySplit || islandB->_maySplit;
								islandB->_isInvalid = true;
								if (islandA->_maySplit)
									_splitIsland.push({ (int)islandA->_objs.size(), islandA->_id, islandA });
							}
							else
							{
								objsB.reserve(objsA.size() + objsB.size());
								collisionsB.reserve(collisionsA.size() + collisionsB.size() + 1);
								for (auto& obj : objsA)
								{
									obj->_island = islandB;
									objsB.push_back(obj);
								}
								for (auto& collision : collisionsA)
									collisionsB.push_back(collision);
								collisionsB.push_back(c);
								islandB->_maySplit = islandA->_maySplit || islandB->_maySplit;
								islandA->_isInvalid = true;
								if (islandB->_maySplit)
									_splitIsland.push({ (int)islandB->_objs.size(), islandB->_id, islandB });
							}
						}
					}
				}
				return c.isInvalid() || !c._isTrigger;
			});
	}
}
void World::updateIslands(float dt, int subStep)
{
	ZoneScoped;
	{
		ZoneScopedN("pick split island");
		while (!_splitIsland.empty())
		{
			auto [bodies, islandID, island] = _splitIsland.top();
			_splitIsland.pop();
			if (bodies != island->_objs.size() || island->_isInvalid || !island->_maySplit)
				continue;
			island->_split = true;
			break;
		}
	}

	{
		ZoneScopedN("push island simulation job");
		std::lock_guard<std::mutex> lock(_jobMtx);
		for (int i = 2; i < _islands.size(); ++i)
			if (!_islands[i]->_isInvalid)
			{
				_jobs.push([this, i, dt, subStep]() { this->simulateIsland(_islands[i], dt, subStep); });
				++_cnt;
			}
		_jobCV.notify_all();
	}
	{
		std::unique_lock<std::mutex> lock(_cntMtx);
		_cntCV.wait(lock, [this]() { return _cnt == 0; });
	}

	{
		ZoneScopedN("erase invalid island");
		std::erase_if(_islands, [this](auto& island)
			{
				if (island->_isInvalid)
				{
					_islandPool.release(island);
					return true;
				}
				return false;
			});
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
	{
		std::vector<Collision>& collisions = collider->attachedObj()._island->_collisions;
		for (auto it = collisions.begin(); it != collisions.end();)
		{
			it = std::find_if(it, collisions.end(),
				[collider](auto& c) { return c._colliderA == collider || c._colliderB == collider; });
			if (it == collisions.end())
				break;
			it->invalidate();
			++it;
		}
	}
	{
		std::vector<Collision>& collisions = _islands[1]->_collisions;
		for (auto it = collisions.begin(); it != collisions.end();)
		{
			it = std::find_if(it, collisions.end(),
				[collider](auto& c) { return c._colliderA == collider || c._colliderB == collider; });
			if (it == collisions.end())
				break;
			it->invalidate();
			++it;
		}
	}
}
void World::move(Collider* collider)
{
	_bvh.move(collider);
	_queryNodes.push_back(collider->node());
}
void World::tMain()
{
	tracy::SetThreadName("Worker Thread");
	std::function<void()> job;

	while (_running)
	{
		{
			std::unique_lock<std::mutex> lock(_jobMtx);
			_jobCV.wait(lock, [this]() { return !_jobs.empty() || !_running; });
			if (!_running)
				return;
			job = std::move(_jobs.front());
			_jobs.pop();
		}

		job();

		{
			std::lock_guard<std::mutex> lock(_cntMtx);
			--_cnt;
			if (_cnt == 0)
				_cntCV.notify_one();
		}
	}
}
void World::broadPhase(int idx)
{
	ZoneScoped;
	std::span<BVHNode*> s(_queryNodes);
	size_t cnt = (_queryNodes.size() / _threadCnt);
	size_t offset = cnt * idx;
	s = (idx + 1 == _threadCnt) ? s.subspan(offset) : s.subspan(offset, cnt);
	auto& candidates = _bvh.makeCandidates(s);

	std::unique_lock<std::mutex> lock(_newPairMtx);
	_orderCV.wait(lock, [this, idx]() { return _order == idx; });
	for (auto& c : candidates)
		_newPairs.push_back(c);
	++_order;
	_orderCV.notify_all();
}
void World::narrowPhase(int idx)
{
	ZoneScoped;
	int totalSum = *(_cSum.end() - 1);
	int quotient = totalSum / _threadCnt;
	int quota = (idx != _threadCnt - 1) ? quotient : (quotient + totalSum % _threadCnt);
	int start = quotient * idx;
	int islandIdx = std::upper_bound(_cSum.begin(), _cSum.end(), start) - _cSum.begin();
	int cIdx = 0;
	for (int i = start; i < start + quota; ++i)
	{
		while (true)
		{
			if (i < _cSum[islandIdx])
				break;
			++islandIdx;
		}
		cIdx = i - _cSum[islandIdx - 1];
		std::vector<Collision>& collisions = _islands[islandIdx]->_collisions;
		if (!collisions[cIdx].isInvalid())
		{
			if (collisions[cIdx].narrowPhase())
			{
				switch (collisions[cIdx]._evt)
				{
				case CollisionEvtType::ENTER: collisions[cIdx]._evt = CollisionEvtType::STAY; break;
				case CollisionEvtType::NONE: collisions[cIdx]._evt = CollisionEvtType::ENTER; break;
				}
			}
			else
			{
				switch (collisions[cIdx]._evt)
				{
				case CollisionEvtType::ENTER:
				case CollisionEvtType::STAY: collisions[cIdx]._evt = CollisionEvtType::EXIT; break;
				case CollisionEvtType::NONE: collisions[cIdx]._colliderA = collisions[cIdx]._colliderB = nullptr; break;
				}
			}
		}
	}
}
void World::simulateIsland(Island* island, float dt, int subStep)
{
	island->update(_gravity, dt, subStep);
	if (!island->_split)
		return;

	{
		ZoneScopedN("split island");
		// split island
		thread_local FastStack<Object*> stk;
		for (auto& obj : island->_objs)
			if (obj->_island == island)
			{
				Island* newIsland = _islandPool.get();
				if (newIsland->_id == -1)
					newIsland->_id = ++_islandID;
				obj->_island = newIsland;
				newIsland->_objs.push_back(obj);
				stk.push(obj);
				while (!stk.empty())
				{
					Object* o = stk.top();
					stk.pop();
					for (auto& col : o->_colliders)
						for (auto& otherCol : col->overlapped())
						{
							Object& otherObj = otherCol->attachedObj();
							if (otherObj._island == island)
							{
								otherObj._island = newIsland;
								newIsland->_objs.push_back(&otherObj);
								stk.push(&otherObj);
							}
						}
				}
				std::erase_if(island->_collisions, [newIsland](auto& c)
					{
						Object& objA = c._colliderA->attachedObj();
						Object& objB = c._colliderB->attachedObj();
						if (objA._island == newIsland || objB._island == newIsland)
						{
							newIsland->_collisions.push_back(c);
							return true;
						}
						return false;
					});

				_islands.push_back(newIsland);
			}
		island->_isInvalid = true;
	}
}
#pragma endregion