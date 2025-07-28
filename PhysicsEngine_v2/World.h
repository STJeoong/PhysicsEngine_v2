#pragma once
#include <vector>
#include <concepts>
#include <thread>
#include <condition_variable>
#include <tuple>
#include <mutex>
#include <functional>
#include <span>
#include "Vec2.h"
#include "FastVector.h"
#include "FastQueue.h"
#include "FastMaxHeap.h"
#include "ObjectPool.h"
#include "BVH.h"
#include "Collision.h"
#include "Island.h"
#include "TJPBodyEnums.h"
class Object;
class Collider;
class BVHNode;
class World
{
	friend class Object;
	friend class Collider;
public:
	World(int threadCount = 12);
	~World();
	template<typename T, typename ...Args> requires std::derived_from<T, Object> && std::constructible_from<T, World*, Args...>
	T* instantiate(Args&&... args);
	void remove(Object* obj);
	void update(float dt, int subStep);
	void gravity(const Vec2& newGravity) { _gravity = newGravity; }
private:
	void updateCollisions();
	void updateIslands(float dt, int subStep);
	void add(Collider* collider);
	void remove(Collider* collider);
	void move(Collider* collider);
	void tMain();
	void broadPhase(int idx);
	void narrowPhase(int idx);
	void simulateIsland(Island* island, float dt, int subStep);

	BVH _bvh;
	std::vector<Object*> _objs;
	std::vector<BVHNode*> _queryNodes;
	uint8_t _order; // broad-phase order (for determinism)
	std::condition_variable _orderCV;
	FastVector<std::pair<BVHNode*, BVHNode*>> _newPairs;
	std::mutex _newPairMtx; // mutex for new pairs
	FastVector<int> _cSum; // 누적합

	int _islandID = -1; // TODO : overflow?
	Vec2 _gravity;
	std::vector<Island*> _islands; // _island[0]은 사용 안함. _island[1]은 특수목적 가상 아일랜드. _island[1]에 새로운 충돌쌍을 넣을거임.
	ObjectPool<Island> _islandPool;
	FastMaxHeap<std::tuple<int, int, Island*>> _splitIsland;


	// for parallel
	bool _running = true;
	int _threadCnt = 0;
	std::vector<std::thread> _workers;
	std::condition_variable _jobCV; // condition variable for jobs
	std::mutex _jobMtx; // mutex for jobs
	FastQueue<std::function<void()>> _jobs;
	std::condition_variable _cntCV; // condition variable for cnt
	std::mutex _cntMtx; // mutex for cnt
	int _cnt = 0;
};

template<typename T, typename ...Args> requires std::derived_from<T, Object> && std::constructible_from<T, World*, Args...>
inline T* World::instantiate(Args&& ...args)
{
	T* ret = new T(this, std::forward<Args>(args)...);

	_objs.push_back(ret);
	if (ret->type() == BodyType::STATIC)
	{
		ret->_island = _islands[1];
		return ret;
	}

	Island* newIsland = _islandPool.get();
	newIsland->_objs.push_back(ret);
	ret->_island = newIsland;
	if (newIsland->_id == -1)
		newIsland->_id = ++_islandID;
	_islands.push_back(newIsland);
	return ret;
}