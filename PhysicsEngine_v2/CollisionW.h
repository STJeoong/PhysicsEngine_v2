#pragma once
#include "Vec2W.h"
#include "Mat22W.h"

struct ObjectW;
class Object;
class Collision;
class CollisionW
{
	friend class Island;
public:
	bool empty() const { return _size == 0; }
	bool full() const { return _size == WIDE_WIDTH; }
	void push(Collision& c, float dt, float hertz);
	void warmStart();
	void solve(float dt, bool useBias);
	void update();
	void applyBounciness();
	void storeImpulse();
private:
	ObjectW gather(Object* p[WIDE_WIDTH]);
	void scatter(const ObjectW& obj, Object* p[WIDE_WIDTH]);
	 
	uint8_t _size = 0;
	Object* _criteria[WIDE_WIDTH] = {}; // localNormal
	Object* _objA[WIDE_WIDTH] = {};
	Object* _objB[WIDE_WIDTH] = {};
	Collision* _collision[WIDE_WIDTH] = {};
	FloatW _invMA;
	FloatW _invMB;
	FloatW _invIA;
	FloatW _invIB;
	Vec2W _offsetA;
	Vec2W _offsetB;

	FloatW _bouncinessBias;
	FloatW _friction;

	FloatW _biasRate;
	FloatW _massScale;
	FloatW _impulseScale;

	Vec2W _localPA;
	Vec2W _localPB;
	Vec2W _rA;
	Vec2W _rB;
	Vec2W _localNormal;
	Vec2W _normal;
	Vec2W _tangent;
	FloatW _normalImpulse;
	FloatW _tangentImpulse;
	FloatW _depth;

	FloatW _normalEffMass;
	FloatW _tangentEffMass;
};