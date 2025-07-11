#pragma once
#include "TJPMath.h"
#include "FastMinHeap.h"
#include "FastVector.h"
#include "Contact.h"

class Collider;
class Collision
{
	friend class World;
public:
	Collision(Collider* colliderA, Collider* colliderB);
	bool isInvalid() const;
	const Contact* contacts() const { return _contacts; }
	int contactSize() const { return _size; }
private:
	void init();
	void update();
	void solveVelocityConstraint();
	void solvePositionConstraint();
	void invalidate();
	bool narrowPhase();
	bool gjk(FastVector<Vec2>& points);
	void epa(FastVector<Vec2>& points);
	void generateContact(const Vec2& normal);
	//void generateContact(const Vec2& normal, bool isCircleA, bool isCircleB, bool isEdgeA, bool isEdgeB);
	void circleCircle(const Vec2& normal);
	void circleEdge(const Vec2& normal);
	void circlePoint(const Vec2& normal);
	void polygonPolygon(const Vec2& normal, bool isEdgeA);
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
};