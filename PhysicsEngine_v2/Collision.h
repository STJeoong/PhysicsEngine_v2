#pragma once
#include "TJPMath.h"
#include "Contact.h"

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
	const Contact* contacts() const { return _contacts; }
	int contactSize() const { return _size; }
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
	void circlePoint(const Vec2& normal);
	void polygonPolygon(const Vec2& normal, bool isEdgeA);
	void invalidate();
	void fill(FastVector<Vec2>& points);

	Collider* _colliderA = nullptr;
	Collider* _colliderB = nullptr;
	Contact _contacts[2] = {};
	int _size = 0;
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
};