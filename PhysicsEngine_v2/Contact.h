#pragma once
#include "TJPMath.h"
class Collider;
class Contact
{
	friend class Collision;
public:
	Collider* colliderA() const { return _colliderA; }
	Collider* colliderB() const { return _colliderB; }
	Vec2 localPA() const { return _localPA; }
	Vec2 localPB() const { return _localPB; }
private:
	void warmStart();
	void computeInitialValues(float bounciness, float threshold);
	void solveVelocityConstraint(float friction);
	void solvePositionConstraint();
	void update();

	Collider* _colliderA = nullptr;
	Collider* _colliderB = nullptr;
	Vec2 _localPA = {};
	Vec2 _localPB = {};
	Vec2 _rA = {};
	Vec2 _rB = {};
	Vec2 _localNormal = {};
	Vec2 _normal = {};
	Vec2 _tangent = {};
	float _normalImpulse = 0.0f;
	float _tangentImpulse = 0.0f;
	float _depth = 0.0f;

	float _normalEffMass = 0.0f;
	float _tangentEffMass = 0.0f;

	float _bouncinessBias = 0.0f;

	bool _isCircleA = false;
	bool _isCircleB = false;
	bool _isEdgeA = false;
	bool _isEdgeB = false;
	uint8_t _key = 0; // けけけけ けけけけ. 1bit : point(0), edge(1), 3bit : point or edge index. A(4bit. 1+3) B(4bit. 1+3)
};