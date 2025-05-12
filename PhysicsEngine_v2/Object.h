#pragma once
#include <vector>
#include "Vec2.h"

enum class ObjectType
{
	STATIC,
	KINEMATIC,
	DYNAMIC
};

class Collider;
class Object
{
	friend class World;
public:
	Object(const ObjectType& type);
	~Object();
	void addCollider(Collider* collider);
	void removeCollider(Collider* collider);
	ObjectType type() const { return _objType; }
private:

	ObjectType _objType = ObjectType::STATIC;
	std::vector<Collider*> _colliders;
	float _gravityScale = 1.0f;
	float _mass = 0.0f;
	float _inertia = 0.0f;
	float _invMass = FLT_MAX;
	float _invInertia = FLT_MAX;

	Vec2 _pos = {};
	Vec2 _force = {};
	float _torque = 0.0f;
	Vec2 _linearVelocity = {};
	float _angularVelocity = 0.0f;
};