#include "pch.h"
#include "Contact.h"
#include "Collider.h"
#include "Object.h"

void Contact::warmStart()
{
	Object& objA = _colliderA->attachedObj();
	Object& objB = _colliderB->attachedObj();
	Vec2 v = _normal * _normalImpulse + _tangent * _tangentImpulse;

	objA._linearV -= v * objA.invM();
	objA._angularV -= Vec2::cross(_rA, v) * objA.invI();
	objB._linearV += v * objB.invM();
	objB._angularV += Vec2::cross(_rB, v) * objB.invI();
}
void Contact::computeInitialValues(float bounciness, float threshold)
{
	Object& objA = _colliderA->attachedObj();
	Object& objB = _colliderB->attachedObj();
	float invIA = objA.invI();
	float invIB = objB.invI();
	float invMA = objA.invM();
	float invMB = objB.invM();

	{
		float rdA = Vec2::cross(_rA, _normal);
		float rdB = Vec2::cross(_rB, _normal);
		_normalEffMass = invMA + invMB + invIA * rdA * rdA + invIB * rdB * rdB;
	}
	{
		float rdA = Vec2::cross(_rA, _tangent);
		float rdB = Vec2::cross(_rB, _tangent);
		_tangentEffMass = invMA + invMB + invIA * rdA * rdA + invIB * rdB * rdB;
	}

	float vRel = Vec2::dot(_normal, objB._linearV + Vec2::cross(objB._angularV, _rB) - objA._linearV - Vec2::cross(objA._angularV, _rA));
	_bouncinessBias = 0.0f;
	if (vRel < -threshold)
		_bouncinessBias = bounciness * vRel;
}
void Contact::solveVelocityConstraint(float friction)
{
	Object& objA = _colliderA->attachedObj();
	Object& objB = _colliderB->attachedObj();
	float invIA = objA.invI();
	float invIB = objB.invI();
	float invMA = objA.invM();
	float invMB = objB.invM();

	// Solve tangent constraints first because non-penetration is more important than friction.
	{
		Vec2 dv = objB._linearV + Vec2::cross(objB._angularV, _rB) - objA._linearV - Vec2::cross(objA._angularV, _rA);
		float tLambda = -Vec2::dot(_tangent, dv) * _tangentEffMass;
		float oldImpulse = _tangentImpulse;
		float maxImpulse = _normalImpulse * friction;
		_tangentImpulse = std::clamp(oldImpulse + tLambda, -maxImpulse, maxImpulse);
		tLambda = _tangentImpulse - oldImpulse;

		Vec2 p = _tangent * tLambda;
		objA._linearV -= invMA * p;
		objA._angularV -= invIA * Vec2::cross(_rA, p);
		objB._linearV += invMB * p;
		objB._angularV += invIB * Vec2::cross(_rB, p);
	}
	{
		Vec2 dv = objB._linearV + Vec2::cross(objB._angularV, _rB) - objA._linearV - Vec2::cross(objA._angularV, _rA);
		float nLambda = -(Vec2::dot(_normal, dv) + _bouncinessBias) * _normalEffMass;
		if (nLambda < 0.0f)
			nLambda = std::max(nLambda, -_normalImpulse);
		_normalImpulse += nLambda;

		Vec2 p = _normal * nLambda;
		objA._linearV -= invMA * p;
		objA._angularV -= invIA * Vec2::cross(_rA, p);
		objB._linearV += invMB * p;
		objB._angularV += invIB * Vec2::cross(_rB, p);
	}
}
void Contact::solvePositionConstraint()
{
	this->update();
}
void Contact::update()
{
}
bool Contact::operator==(const Contact& other) const
{
	return false;
}