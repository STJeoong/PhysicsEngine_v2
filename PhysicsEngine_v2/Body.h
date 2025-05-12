#pragma once
#include <vector>
#include "Vec2.h"

enum class BodyType
{
	STATIC,
	KINEMATIC,
	DYNAMIC
};

class Collider;
class Body
{
	friend class World;
public:
	Body(const BodyType& type);
	~Body();
	void addCollider(Collider* collider);
	void removeCollider(Collider* collider);
	BodyType type() const { return _type; }
private:

	BodyType _type = BodyType::STATIC;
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