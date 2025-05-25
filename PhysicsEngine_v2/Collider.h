#pragma once
#include <vector>
#include "AABB.h"
class BVHNode;
class Object;
class Collider
{
	friend class Object;
	friend class World;
public:
	Collider(Object* obj) : _attachedObj(*obj) {}
	virtual ~Collider() = default;
	const AABB& aabb() const { return _aabb; }
	BVHNode* node() const { return _node; }
	bool isTrigger() const { return _isTrigger; }
	float friction() const { return _friction; }
	float bounciness() const { return _bounciness; }
	float bouncinessThreshold() const { return _bouncinessThreshold; }
	float mass() const { return _mass; }
	float inertia() const { return _inertia; }
protected:
	Object& _attachedObj;
	AABB _aabb = {};
	BVHNode* _node = nullptr;
	std::vector<Collider*> _overlapped;

	Vec2 _offset = {};
	bool _isTrigger = false;
	float _density = 1.0f;
	float _friction = 0.4f;
	float _bounciness = 0.0f;
	float _bouncinessThreshold = 1.0f;
	float _mass = 0.0f;
	float _inertia = 0.0f;
private:
	virtual void updateAABB() = 0;
};