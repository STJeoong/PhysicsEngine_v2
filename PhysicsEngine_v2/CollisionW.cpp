#include "pch.h"
#include "CollisionW.h"
#include "Collision.h"
#include "Object.h"
#include "Collider.h"

#pragma region public
void CollisionW::push(Collision& c, float dt, float hertz)
{
	Object& objA = c._colliderA->attachedObj();
	Object& objB = c._colliderB->attachedObj();
	Collider& colA = *(c._colliderA);
	Collider& colB = *(c._colliderB);
	uint8_t i = _size;

	_criteria[i] = c._isA ? &objA : &objB;
	_objA[i] = &objA;
	_objB[i] = &objB;
	_collision[i] = &c;
	_invMA.v[i] = objA.invM();
	_invMB.v[i] = objB.invM();
	_invIA.v[i] = objA.invI();
	_invIB.v[i] = objB.invI();
	_offsetA.x.v[i] = colA.offset().x;
	_offsetA.y.v[i] = colA.offset().y;
	_offsetB.x.v[i] = colB.offset().x;
	_offsetB.y.v[i] = colB.offset().y;
	_bouncinessBias.v[i] = c._bouncinessBias;
	_friction.v[i] = c._friction;
	_biasRate.v[i] = c._biasRate;
	_massScale.v[i] = c._massScale;
	_impulseScale.v[i] = c._impulseScale;
	_localPA.x.v[i] = c._localPA.x;
	_localPA.y.v[i] = c._localPA.y;
	_localPB.x.v[i] = c._localPB.x;
	_localPB.y.v[i] = c._localPB.y;
	_rA.x.v[i] = c._rA.x;
	_rA.y.v[i] = c._rA.y;
	_rB.x.v[i] = c._rB.x;
	_rB.y.v[i] = c._rB.y;
	_localNormal.x.v[i] = c._localNormal.x;
	_localNormal.y.v[i] = c._localNormal.y;
	_normal.x.v[i] = c._normal.x;
	_normal.y.v[i] = c._normal.y;
	_tangent.x.v[i] = c._tangent.x;
	_tangent.y.v[i] = c._tangent.y;
	_normalImpulse.v[i] = c._normalImpulse;
	_tangentImpulse.v[i] = c._tangentImpulse;
	_depth.v[i] = c._depth;
	_normalEffMass.v[i] = c._normalEffMass;
	_tangentEffMass.v[i] = c._tangentEffMass;
	++_size;
}
void CollisionW::warmStart()
{
	ObjectStateW objA = this->gather(_objA);
	ObjectStateW objB = this->gather(_objB);
	Vec2W v = _normal * _normalImpulse + _tangent * _tangentImpulse;

	objA.linearV -= v * _invMA;
	objA.angularV -= Vec2W::cross(_rA, v) * _invIA;
	objB.linearV += v * _invMB;
	objB.angularV += Vec2W::cross(_rB, v) * _invIB;
	this->scatter(objA, _objA);
	this->scatter(objB, _objB);
}
void CollisionW::solve(float dt, bool useBias)
{
	static FloatW MAX_CORRECTION = 3.0f;
	FloatW bias = 0.0f;
	FloatW massScale = 1.0f;
	FloatW impulseScale = 0.0f;

	ObjectStateW objA = this->gather(_objA);
	ObjectStateW objB = this->gather(_objB);
	ps mask = cmp_ps<_CMP_LT_OQ>(_depth.p, setzero_ps());
	if (useBias)
	{
		bias = blendv_ps(min_ps(MAX_CORRECTION.p, (_massScale * _biasRate * _depth).p), (_depth / dt).p, mask);
		massScale = blendv_ps(_massScale.p, set1_ps(1.0f), mask);
		impulseScale = blendv_ps(_impulseScale.p, setzero_ps(), mask);
	}
	else
		bias = blendv_ps(setzero_ps(), (_depth / dt).p, mask);

	{
		Vec2W dv = objB.linearV + Vec2W::cross(objB.angularV, _rB) - objA.linearV - Vec2W::cross(objA.angularV, _rA);
		FloatW tLambda = Vec2W::dot(_tangent, dv) * _tangentEffMass;
		FloatW oldImpulse = _tangentImpulse;
		FloatW maxImpulse = _normalImpulse * _friction;
		_tangentImpulse = clamp_ps((oldImpulse - tLambda).p, (maxImpulse * -1.0f).p, maxImpulse.p);
		tLambda = _tangentImpulse - oldImpulse;

		Vec2W p = _tangent * tLambda;
		objA.linearV -= _invMA * p;
		objA.angularV -= _invIA * Vec2W::cross(_rA, p);
		objB.linearV += _invMB * p;
		objB.angularV += _invIB * Vec2W::cross(_rB, p);
	}
	{
		Vec2W dv = objB.linearV + Vec2W::cross(objB.angularV, _rB) - objA.linearV - Vec2W::cross(objA.angularV, _rA);
		FloatW nLambda = _normalEffMass * (massScale * Vec2W::dot(_normal, dv) - bias) + impulseScale * _normalImpulse;
		nLambda = min_ps(nLambda.p, _normalImpulse.p);
		_normalImpulse -= nLambda;

		Vec2W p = _normal * nLambda;
		objA.linearV += _invMA * p;
		objA.angularV += _invIA * Vec2W::cross(_rA, p);
		objB.linearV -= _invMB * p;
		objB.angularV -= _invIB * Vec2W::cross(_rB, p);
	}
	this->scatter(objA, _objA);
	this->scatter(objB, _objB);
}
void CollisionW::update()
{
	ObjectStateW objA = this->gather(_objA);
	ObjectStateW objB = this->gather(_objB);
	ObjectStateW criteria = this->gather(_criteria);
	Mat22W rotA(objA.rot);
	Mat22W rotB(objB.rot);
	Mat22W rotCriteria(criteria.rot);
	Vec2W cA = objA.pos + rotA * _offsetA;
	Vec2W cB = objB.pos + rotB * _offsetB;
	Vec2W pA = objA.pos + rotA * (_offsetA + _localPA);
	Vec2W pB = objB.pos + rotB * (_offsetB + _localPB);

	_normal = rotCriteria * _localNormal;
	_tangent = Vec2W::cross(_normal, 1.0f);
	_rA = pA - cA;
	_rB = pB - cB;
	_depth = Vec2W::dot(pA - pB, _normal);
}
void CollisionW::applyBounciness()
{
	ObjectStateW objA = this->gather(_objA);
	ObjectStateW objB = this->gather(_objB);

	Vec2W dv = objB.linearV + Vec2W::cross(objB.angularV, _rB) - objA.linearV - Vec2W::cross(objA.angularV, _rA);
	FloatW nLambda = _normalEffMass * (Vec2W::dot(_normal, dv) + _bouncinessBias);
	nLambda = min_ps(nLambda.p, _normalImpulse.p);
	_normalImpulse -= nLambda;

	Vec2W p = _normal * nLambda;
	objA.linearV += _invMA * p;
	objA.angularV += _invIA * Vec2W::cross(_rA, p);
	objB.linearV -= _invMB * p;
	objB.angularV -= _invIB * Vec2W::cross(_rB, p);

	this->scatter(objA, _objA);
	this->scatter(objB, _objB);
}
#pragma endregion





#pragma region private
ObjectStateW CollisionW::gather(Object* p[WIDE_WIDTH])
{
	ObjectStateW ret = {};

	for (int i = 0; i < WIDE_WIDTH; ++i)
	{
		if (p[i] == nullptr)
			break;
		const Vec2& linearV = p[i]->linearV();
		const Vec2& pos = p[i]->pos();

		ret.linearV.x.v[i] = linearV.x;
		ret.linearV.y.v[i] = linearV.y;
		ret.angularV.v[i] = p[i]->angularV();
		ret.pos.x.v[i] = pos.x;
		ret.pos.y.v[i] = pos.y;
		ret.rot.v[i] = p[i]->rot();
	}
	return ret;
}
void CollisionW::scatter(const ObjectStateW& obj, Object* p[WIDE_WIDTH])
{
	for (int i = 0; i < WIDE_WIDTH; ++i)
	{
		if (p[i] == nullptr)
			return;
		p[i]->_linearV.x = obj.linearV.x.v[i];
		p[i]->_linearV.y = obj.linearV.y.v[i];
		p[i]->_angularV = obj.angularV.v[i];
		p[i]->_pos.x = obj.pos.x.v[i];
		p[i]->_pos.y = obj.pos.y.v[i];
		p[i]->_rot = obj.rot.v[i];
	}
}
void CollisionW::storeImpulse()
{
	for (int i = 0; i < WIDE_WIDTH; ++i)
	{
		if (_collision[i] == nullptr)
			return;
		_collision[i]->_normalImpulse = _normalImpulse.v[i];
		_collision[i]->_tangentImpulse = _tangentImpulse.v[i];
	}
}
#pragma endregion