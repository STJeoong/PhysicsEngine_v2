#pragma once
#include <vector>
#include <concepts>
#include "Vec2.h"
#include "FastQueue.h"
#include "BVH.h"
class Object;
class Collider;
class World
{
public:
	~World();
	template<typename T, typename ...Args> requires std::derived_from<T, Object> && std::constructible_from<T, Args...>
	T* instantiate(Args&&... args);
	void add(Object* body);
	void remove(Object* body);
	void add(Collider* collider);
	void remove(Collider* collider);
	void move(Collider* collider);
	void update(float dt, int vIter, int pIter);
	void gravity(const Vec2& newGravity);
private:
	void integrateVelocity(float dt);

	Vec2 _gravity;
	std::vector<Object*> _objs;
	FastQueue<Object*> _deletedObjs;
	BVH _bvh;
	std::vector<BVHNode*> _queryNodes;
	std::vector<std::pair<BVHNode*, BVHNode*>> _oldPairs;
	std::vector<std::pair<BVHNode*, BVHNode*>> _newPairs;
};

template<typename T, typename ...Args> requires std::derived_from<T, Object> && std::constructible_from<T, Args...>
inline T* World::instantiate(Args && ...args)
{
	T* ret = new T(std::forward<Args>(args)...);
	_objs.push_back(ret);
	return ret;
}