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
		float rnA = Vec2::cross(_rA, _normal);
		float rnB = Vec2::cross(_rB, _normal);
		_normalEffMass = invMA + invMB + invIA * rnA * rnA + invIB * rnB * rnB;
		_normalEffMass = _normalEffMass > 0.0f ? 1.0f / _normalEffMass : 0.0f;
	}
	{
		float rtA = Vec2::cross(_rA, _tangent);
		float rtB = Vec2::cross(_rB, _tangent);
		_tangentEffMass = invMA + invMB + invIA * rtA * rtA + invIB * rtB * rtB;
		_tangentEffMass = _tangentEffMass > 0.0f ? 1.0f / _tangentEffMass : 0.0f;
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
	static const float BAUMGARTE = 0.2f;
	static const float SLOP = 0.005f;
	static const float MAX_LINEAR_CORRECTION = 0.2f;

	this->update();

	Object& objA = _colliderA->attachedObj();
	Object& objB = _colliderB->attachedObj();
	float invIA = objA.invI();
	float invIB = objB.invI();
	float invMA = objA.invM();
	float invMB = objB.invM();
	float rnA = Vec2::cross(_rA, _normal);
	float rnB = Vec2::cross(_rB, _normal);
	//float bias = std::clamp(BAUMGARTE * (_depth - SLOP), 0.0f, MAX_LINEAR_CORRECTION);
	float bias = std::max(BAUMGARTE * (_depth - SLOP), 0.0f);
	float effMass = invMA + invMB + invIA * rnA * rnA + invIB * rnB * rnB;
	effMass = effMass > 0.0f ? 1.0f / effMass : 0.0f;
	float nLambda = bias * effMass;
	Vec2 p = nLambda * _normal;

	objA._pos -= invMA * p;
	objA._rot -= invIA * Vec2::cross(_rA, p);
	objB._pos += invMB * p;
	objB._rot += invIB * Vec2::cross(_rB, p);
}
void Contact::update()
{
	Vec2 cA = _colliderA->toWorld({});
	Vec2 cB = _colliderB->toWorld({});
	Vec2 pA, pB;

	if (_isCircleA && _isCircleB)
	{
		_normal = (cB - cA).normalized();
		pA = _colliderA->supportPoint(_normal);
		pB = _colliderB->supportPoint(_normal * -1.0f);
	}
	else
	{
		Collider* criteria = nullptr;
		if (_isEdgeA || (_isCircleA && !_isEdgeB))
			criteria = _colliderA;
		else
			criteria = _colliderB;
		_normal = Mat22(criteria->attachedObj().rot()) * _localNormal;
		pA = _colliderA->toWorld(_localPA);
		pB = _colliderB->toWorld(_localPB);
	}
	/*else if (_isCircleA && _isEdgeB)
	{
		_normal = Mat22(_colliderB->attachedObj().rot()) * _localNormal;
		pA = _colliderA->supportPoint(_normal);
		pB = _colliderB->toWorld(_localPB);
	}
	else if (_isCircleB && _isEdgeA)
	{
		_normal = Mat22(_colliderA->attachedObj().rot()) * _localNormal;
		pA = _colliderA->toWorld(_localPA);
		pB = _colliderB->supportPoint(_normal * -1.0f);
	}
	else
	{
		Collider* criteria = nullptr;
		if (_isCircleA || _isEdgeA)
			criteria = _colliderA;
		else
			criteria = _colliderB;
		_normal = Mat22(criteria->attachedObj().rot()) * _localNormal;
		pA = _colliderA->toWorld(_localPA);
		pB = _colliderB->toWorld(_localPB);
	}*/
	_rA = pA - cA;
	_rB = pB - cB;
	_depth = Vec2::dot(pA - pB, _normal);
}