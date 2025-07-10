#pragma once
#include <vector>
#include <concepts>
#include "Vec2.h"
#include "FastVector.h"
#include "BVH.h"
#include "Collision.h"
class Object;
class Collider;
class World
{
	friend class Object;
	friend class Collider;
public:
	~World();
	template<typename T, typename ...Args> requires std::derived_from<T, Object> && std::constructible_from<T, World*, Args...>
	T* instantiate(Args&&... args);
	void remove(Object* obj);
	void update(float dt, int vIter, int pIter);
	void gravity(const Vec2& newGravity) { _gravity = newGravity; }
private:
	void add(Collider* collider);
	void remove(Collider* collider);
	void move(Collider* collider, const AABB& sweepAABB, const Vec2& displacement);
	void updateCollisions();
	void integrateVelocity(float dt);
	void integratePosition(float dt);

	Vec2 _gravity;
	std::vector<Object*> _objs;
	BVH _bvh;
	std::vector<BVHNode*> _queryNodes;
	std::vector<Collision> _collisions;
	FastVector<std::pair<BVHNode*, BVHNode*>> _newPairs;
};

template<typename T, typename ...Args> requires std::derived_from<T, Object> && std::constructible_from<T, World*, Args...>
inline T* World::instantiate(Args&& ...args)
{
	T* ret = new T(this, std::forward<Args>(args)...);
	_objs.push_back(ret);
	return ret;
}