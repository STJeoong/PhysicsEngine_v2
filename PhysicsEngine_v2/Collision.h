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
	void preSolve();
	void solveVelocityConstraint();
	void solvePositionConstraint();
	bool narrowPhase();
	bool gjk(FastVector<Vec2>& points);
	void epa(FastVector<Vec2>& points);
	void generateContact(const Vec2& normal);
	//void generateContact(const Vec2& normal, bool isCircleA, bool isCircleB, bool isEdgeA, bool isEdgeB);
	void circleCircle(const Vec2& normal);
	void circleEdge(const Vec2& normal);
	void circlePoint(const Vec2& normal);
	void polygonPolygon(const Vec2& normal, bool isEdgeA);
	void invalidate();
	void fill(FastVector<Vec2>& points);
	//bool sat(); // sat는 deep penetration에 대한 normal에 대응하지 못함(어떻게 하려면 할 수도?)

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
};