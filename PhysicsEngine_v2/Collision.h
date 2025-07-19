#pragma once
#include "TJPMath.h"

template<typename T>
class FastVector;
class Collider;
enum class CollisionEvtType
{
	ENTER,
	STAY,
	EXIT,
	NONE
};
class Collision
{
	friend class Island;
	friend class World;
public:
	Collision() = default;
	Collision(Collider* colliderA, Collider* colliderB);
	bool isInvalid() const { return _colliderA == nullptr || _colliderB == nullptr; }
private:
	void callEvent();
	void preSolve(float dt, float hertz); // compute values
	void warmStart();
	void update();
	void solve(float dt, bool useBias);
	void applyBounciness();
	bool narrowPhase();
	bool gjk(FastVector<Vec2>& points);
	Vec2 epa(FastVector<Vec2>& points);
	void circleCircle(const Vec2& normal, const Vec2& pA, const Vec2& pB);
	void circleEdge(const Vec2& normal);
	bool polygonPolygon(const Vec2& normal, bool isEdgeA);
	void invalidate();
	void fill(FastVector<Vec2>& points);

	Collider* _colliderA = nullptr;
	Collider* _colliderB = nullptr;
	float _bounciness = 0.0f;
	float _bouncinessThreshold = 0.0f;
	float _friction = 0.0f;
	bool _isTrigger = false;
	CollisionEvtType _evt = CollisionEvtType::NONE;
	bool _evtCalled = false; // enter event 호출한적 있는지

	// soft constraint
	float _biasRate = 0.0f;
	float _massScale = 0.0f;
	float _impulseScale = 0.0f;


	// experimental (하나의 contact만 가지기)
	bool _isA = false; // colliderA가 기준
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
};