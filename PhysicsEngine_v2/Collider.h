#pragma once
#include <vector>
#include "AABB.h"
class BVHNode;
class Object;
class World;
class Collider
{
	friend class Object;
	friend class World;
	friend class Collision;
public:
	Collider(Object* obj);
	virtual ~Collider() = default;
	const AABB& aabb() const { return _aabb; }
	Object& attachedObj() const { return _attachedObj; }
	int layer() const { return _layer; }
	void layer(int newLayer) { _layer = newLayer; }
	BVHNode* node() const { return _node; }
	bool isTrigger() const { return _isTrigger; }
	float friction() const { return _friction; }
	float bounciness() const { return _bounciness; }
	float bouncinessThreshold() const { return _bouncinessThreshold; }
	float mass() const { return _mass; }
	float inertia() const { return _inertia; }
	const std::vector<Collider*>& overlapped() const { return _overlapped; }
	Vec2 toLocal(const Vec2& p) const;
	Vec2 toWorld(const Vec2& p) const;
	virtual Vec2 supportPoint(const Vec2& v) const = 0;
	virtual bool isPerpendicularToEdge(const Vec2& v) const = 0;
	virtual constexpr bool isCircle() const = 0;
	virtual uint8_t edgeIdx(const Vec2& v) const = 0;
	virtual uint8_t pointIdx(const Vec2& v) const = 0;
	virtual Vec2 point(uint8_t idx) const = 0;
	virtual int pointCount() const = 0;
	virtual std::pair<float, float> project(const Vec2& axis) const = 0;
protected:
	Object& _attachedObj;
	AABB _aabb = {};
	BVHNode* _node = nullptr;
	std::vector<Collider*> _overlapped;

	Vec2 _offset = {};
	int _layer = 0;
	bool _isTrigger = false;
	float _density = 1.0f;
	float _friction = 0.4f;
	float _bounciness = 0.0f;
	float _bouncinessThreshold = 1.0f;
	float _mass = 0.0f;
	float _inertia = 0.0f;
private:
	virtual void update() = 0; // update information (AABB, points etc...)
};