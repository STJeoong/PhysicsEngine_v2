#pragma once
#include <vector>
#include <concepts>
#include <thread>
#include <condition_variable>
#include <mutex>
#include "Vec2.h"
#include "FastVector.h"
#include "FastQueue.h"
#include "ObjectPool.h"
#include "BVH.h"
#include "Collision.h"
class Object;
class Collider;
class World
{
	friend class Object;
	friend class Collider;
public:
	World(int threadCount = 8);
	~World();
	template<typename T, typename ...Args> requires std::derived_from<T, Object> && std::constructible_from<T, World*, Args...>
	T* instantiate(Args&&... args);
	void remove(Object* obj);
	void update(float dt, int vIter, int pIter);
	void gravity(const Vec2& newGravity) { _gravity = newGravity; }
private:
	void updateCollisions();
	void integrateVelocity(float dt);
	void integratePosition(float dt);
	void add(Collider* collider);
	void remove(Collider* collider);
	void move(Collider* collider);
	void tMain();

	Vec2 _gravity;
	std::vector<Object*> _objs;
	BVH _bvh;
	std::vector<BVHNode*> _queryNodes;
	std::vector<Collision> _collisions;
	FastVector<std::pair<BVHNode*, BVHNode*>> _newPairs;


	// for parallel narrow-phase
	bool _running = true;
	int _threadCnt = 0;
	std::vector<std::thread> _workers;
	std::condition_variable _qCV; // condition variable for queue
	std::mutex _qMtx; // mutex for queue
	FastQueue<int> _q;
	std::condition_variable _cntCV; // condition variable for cnt
	std::mutex _cntMtx; // mutex for cnt
	int _cnt = 0;
};

template<typename T, typename ...Args> requires std::derived_from<T, Object> && std::constructible_from<T, World*, Args...>
inline T* World::instantiate(Args&& ...args)
{
	T* ret = new T(this, std::forward<Args>(args)...);
	_objs.push_back(ret);

	// TODO : create new island
	return ret;
}