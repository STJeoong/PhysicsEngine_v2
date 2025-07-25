#include "pch.h"
#include "Collision.h"
#include "Collider.h"
#include "Object.h"
#include "LayerFilter.h"
#include "AABB.h"
#include "FastMinHeap.h"
#include "FastVector.h"

#pragma region public
Collision::Collision(Collider* colliderA, Collider* colliderB) : _colliderA(colliderA), _colliderB(colliderB)
{
	_isTrigger = _colliderA->isTrigger() || _colliderB->isTrigger();
}
#pragma endregion



#pragma region private
void Collision::callEvent()
{
	Object& objA = _colliderA->attachedObj();
	Object& objB = _colliderB->attachedObj();

	switch (_evt)
	{
	case CollisionEvtType::ENTER:
		_colliderA->_overlapped.push_back(_colliderB);
		_colliderB->_overlapped.push_back(_colliderA);
		_evtCalled = true;
		if (_isTrigger)
		{
			objA.onTriggerEnter(_colliderA, _colliderB);
			objB.onTriggerEnter(_colliderB, _colliderA);
		}
		else
		{
			for (int i = 0; i < MAX_COLOR; ++i)
			{
				int color = (1 << i);
				if (!(objA._colorSet & color) && !(objB._colorSet & color))
				{
					if (objA.type() != BodyType::STATIC)
						objA._colorSet |= color;
					if (objB.type() != BodyType::STATIC)
						objB._colorSet |= color;
					_color = i;
					break;
				}
			}
			objA.onCollisionEnter(this, _colliderA, _colliderB);
			objB.onCollisionEnter(this, _colliderB, _colliderA);
		}
		break;
	case CollisionEvtType::STAY:
		if (_isTrigger)
		{
			objA.onTriggerStay(_colliderA, _colliderB);
			objB.onTriggerStay(_colliderB, _colliderA);
		}
		else
		{
			objA.onCollisionStay(this, _colliderA, _colliderB);
			objB.onCollisionStay(this, _colliderB, _colliderA);
		}
		break;
	case CollisionEvtType::EXIT: this->invalidate(); break;
	case CollisionEvtType::NONE: break;
	}
}
void Collision::preSolve(float dt, float hertz)
{
	// Stiffer for dynamic vs static
	if (_colliderA->attachedObj().type() == BodyType::STATIC || _colliderB->attachedObj().type() == BodyType::STATIC)
		hertz *= 2.0f;

	static const float DAMPING_RATIO = 10.0f; // zeta
	float omega = 2.0f * PI * hertz;
	float a1 = 2.0f * DAMPING_RATIO + dt * omega;
	float a2 = dt * omega * a1;
	float a3 = 1.0f / (1.0f + a2);

	_biasRate = omega / a1;
	_massScale = a2 * a3;
	_impulseScale = a3;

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
	if (vRel < -_bouncinessThreshold)
		_bouncinessBias = _bounciness * vRel;
}
void Collision::warmStart()
{
	Object& objA = _colliderA->attachedObj();
	Object& objB = _colliderB->attachedObj();
	Vec2 v = _normal * _normalImpulse + _tangent * _tangentImpulse;

	objA._linearV -= v * objA.invM();
	objA._angularV -= Vec2::cross(_rA, v) * objA.invI();
	objB._linearV += v * objB.invM();
	objB._angularV += Vec2::cross(_rB, v) * objB.invI();
}
void Collision::update()
{
	Vec2 cA = _colliderA->toWorld({});
	Vec2 cB = _colliderB->toWorld({});
	Collider* criteria = _isA ? _colliderA : _colliderB;
	Vec2 pA, pB;

	pA = _colliderA->toWorld(_localPA);
	pB = _colliderB->toWorld(_localPB);
	_normal = Mat22(criteria->attachedObj().rot()) * _localNormal;
	_tangent = Vec2::cross(_normal, 1.0f);
	_rA = pA - cA;
	_rB = pB - cB;
	_depth = Vec2::dot(pA - pB, _normal);
}
void Collision::solve(float dt, bool useBias)
{
	static const float MAX_CORRECTION = 3.0f;

	float bias = 0.0f;
	float massScale = 1.0f;
	float impulseScale = 0.0f;

	if (_depth < 0.0f)
		bias = _depth / dt;
	else if (useBias)
	{
		bias = std::min(_massScale * _biasRate * _depth, MAX_CORRECTION);
		massScale = _massScale;
		impulseScale = _impulseScale;
	}

	Object& objA = _colliderA->attachedObj();
	Object& objB = _colliderB->attachedObj();
	float invIA = objA.invI();
	float invIB = objB.invI();
	float invMA = objA.invM();
	float invMB = objB.invM();

	// Solve tangent constraints first because non-penetration is more important than friction.
	{
		Vec2 dv = objB._linearV + Vec2::cross(objB._angularV, _rB) - objA._linearV - Vec2::cross(objA._angularV, _rA);
		float tLambda = Vec2::dot(_tangent, dv) * _tangentEffMass;
		float oldImpulse = _tangentImpulse;
		float maxImpulse = _normalImpulse * _friction;
		_tangentImpulse = std::clamp(oldImpulse - tLambda, -maxImpulse, maxImpulse);
		tLambda = _tangentImpulse - oldImpulse;

		Vec2 p = _tangent * tLambda;
		objA._linearV -= invMA * p;
		objA._angularV -= invIA * Vec2::cross(_rA, p);
		objB._linearV += invMB * p;
		objB._angularV += invIB * Vec2::cross(_rB, p);
	}
	{
		Vec2 dv = objB._linearV + Vec2::cross(objB._angularV, _rB) - objA._linearV - Vec2::cross(objA._angularV, _rA);
		float nLambda = _normalEffMass * (massScale * Vec2::dot(_normal, dv) - bias) + impulseScale * _normalImpulse;
		nLambda = std::min(nLambda, _normalImpulse);
		_normalImpulse -= nLambda;

		Vec2 p = _normal * nLambda;
		objA._linearV += invMA * p;
		objA._angularV += invIA * Vec2::cross(_rA, p);
		objB._linearV -= invMB * p;
		objB._angularV -= invIB * Vec2::cross(_rB, p);
	}
}
void Collision::applyBounciness()
{
	Object& objA = _colliderA->attachedObj();
	Object& objB = _colliderB->attachedObj();
	float invIA = objA.invI();
	float invIB = objB.invI();
	float invMA = objA.invM();
	float invMB = objB.invM();

	Vec2 dv = objB._linearV + Vec2::cross(objB._angularV, _rB) - objA._linearV - Vec2::cross(objA._angularV, _rA);
	float nLambda = _normalEffMass * (Vec2::dot(_normal, dv) + _bouncinessBias);
	nLambda = std::min(nLambda, _normalImpulse);
	_normalImpulse -= nLambda;

	Vec2 p = _normal * nLambda;
	objA._linearV += invMA * p;
	objA._angularV += invIA * Vec2::cross(_rA, p);
	objB._linearV -= invMB * p;
	objB._angularV -= invIB * Vec2::cross(_rB, p);
}
bool Collision::narrowPhase()
{
	thread_local FastVector<Vec2> points(50);
	bool isCircleA = _colliderA->isCircle();
	bool isCircleB = _colliderB->isCircle();
	Object& objA = _colliderA->attachedObj();
	Object& objB = _colliderB->attachedObj();
	const AABB& aabbA = _colliderA->aabb();
	const AABB& aabbB = _colliderB->aabb();

	if (!LayerFilter::detectable(_colliderA->layer(), _colliderB->layer()))
		return false;
	if (&objA == &objB || !aabbA.overlaps(aabbB))
		return false;
	if (((!_colliderA->isTrigger() && !_colliderB->isTrigger()) && (objA.type() != BodyType::DYNAMIC && objB.type() != BodyType::DYNAMIC)))
		return false;
	if (((_colliderA->isTrigger() || _colliderB->isTrigger()) && (objA.type() == BodyType::STATIC && objB.type() == BodyType::STATIC)))
		return false;

	if (isCircleA && isCircleB)
	{
		Vec2 dir = _colliderB->toWorld({}) - _colliderA->toWorld({});
		Vec2 pA = _colliderA->supportPoint(dir, true);
		Vec2 pB = _colliderB->supportPoint(dir * -1.0f, true);
		float depth = Vec2::dot(dir, pA - pB);
		if (depth < 0.0f)
			return false;
		if (_isTrigger)
			return true;
		this->circleCircle(dir.normalized(), pA, pB);
	}
	else
	{
		points.clear();
		if (!this->gjk(points))
			return false;
		if (_isTrigger)
			return true;
		if (points.size() < 3)
			this->fill(points);
		Vec2 normal = this->epa(points);
		bool isEdgeA = _colliderA->isPerpendicularToEdge(normal);
		bool isEdgeB = _colliderB->isPerpendicularToEdge(normal);

		if ((isCircleA && !isEdgeB) || (isCircleB && !isEdgeA)) // circle & point
			this->circleCircle(normal, _colliderA->supportPoint(normal, false), _colliderB->supportPoint(normal * -1.0f, false));
		else if ((isCircleA && isEdgeB) || (isCircleB && isEdgeA)) // circle & edge
			this->circleEdge(normal);
		else if (!this->polygonPolygon(normal, isEdgeA))
			return false;
	}
	_bounciness = std::max(_colliderA->bounciness(), _colliderB->bounciness());
	_bouncinessThreshold = std::min(_colliderA->bouncinessThreshold(), _colliderB->bouncinessThreshold());
	_friction = std::sqrtf(_colliderA->friction() * _colliderB->friction());
	return true;
}
bool Collision::gjk(FastVector<Vec2>& points)
{
	Vec2 supportVec = { 1.0f,0.0f };

	points.push_back(_colliderA->supportPoint(supportVec, true) - _colliderB->supportPoint(supportVec * -1, true));
	supportVec = points[0] * -1;
	if (supportVec.x == 0.0f && supportVec.y == 0.0f)
		return true;

	points.push_back(_colliderA->supportPoint(supportVec, true) - _colliderB->supportPoint(supportVec * -1, true));
	if (Vec2::dot(supportVec, points[1]) < 0.0f)
		return false;
	supportVec = Vec2::cross(Vec2::cross(points[1] - points[0], supportVec), points[1] - points[0]);
	if (supportVec.x == 0.0f && supportVec.y == 0.0f)
		return true;

	points.push_back(_colliderA->supportPoint(supportVec, true) - _colliderB->supportPoint(supportVec * -1, true));
	while (true)
	{
		if (Vec2::dot(supportVec, points[2]) < 0.0f)
			return false;
		Vec2 CA = points[0] - points[2];
		Vec2 CB = points[1] - points[2];
		Vec2 CO = points[2] * -1;
		Vec2 v = Vec2::cross(Vec2::cross(CA, CB), CB);
		if (Vec2::dot(v, CO) > 0.0f) // check Rbc
		{
			supportVec = v;
			points[0] = points[2];
			points[2] = _colliderA->supportPoint(supportVec, true) - _colliderB->supportPoint(supportVec * -1.0f, true);
			if (points[2] == points[0] || points[2] == points[1])
				return false;
			continue;
		}
		v = Vec2::cross(Vec2::cross(CB, CA), CA);
		if (Vec2::dot(v, CO) > 0.0f) // check Rac
		{
			supportVec = v;
			points[1] = points[2];
			points[2] = _colliderA->supportPoint(supportVec, true) - _colliderB->supportPoint(supportVec * -1.0f, true);
			if (points[2] == points[0] || points[2] == points[1])
				return false;
			continue;
		}
		return true;
	}
}
Vec2 Collision::epa(FastVector<Vec2>& points)
{
	thread_local FastMinHeap<std::tuple<float, int, int>> pq(50);

	pq.clear();
	for (int i = 0; i < 3; ++i)
	{
		Line line(points[i], points[(i + 1) % 3]);
		float d = line.squaredDistanceFrom({ 0.0f,0.0f });
		pq.push({ d, i, (i + 1) % 3 });
	}

	Vec2 supportVec;
	for (int i = 0; i < 20; ++i) // max iteration : 20
	{
		auto [d, iA, iB] = pq.top();
		pq.pop();
		Vec2 AB = points[iB] - points[iA];
		Vec2 AO = points[iA] * -1;
		supportVec = Vec2::cross(Vec2::cross(AO, AB), AB);
		if (supportVec.x == 0.0f && supportVec.y == 0.0f)
		{
			Vec2 barycentric = { 0.0f,0.0f };
			for (int j = 0; j < points.size(); ++j)
				barycentric += points[j];
			barycentric /= static_cast<float>(points.size());
			AO = barycentric - points[iA];
			supportVec = Vec2::cross(Vec2::cross(AO, AB), AB);
		}

		Vec2 p = _colliderA->supportPoint(supportVec, true) - _colliderB->supportPoint(supportVec * -1, true);
		Line line(points[iA], points[iB]);
		if (points[iA] == p || points[iB] == p || line.isPointOnTheLine(p))
			break;

		{
			Line line(points[iA], p);
			pq.push({ line.squaredDistanceFrom({0.0f,0.0f}), iA, 3 + i });
		}
		{
			Line line(points[iB], p);
			pq.push({ line.squaredDistanceFrom({0.0f,0.0f}), iB, 3 + i });
		}
		points.push_back(p);
	}
	return supportVec.normalized();
}
void Collision::circleCircle(const Vec2& normal, const Vec2& pA, const Vec2& pB)
{
	_normal = normal;
	_tangent = Vec2::cross(normal, 1.0f);
	_rA = pA - _colliderA->toWorld({});
	_rB = pB - _colliderB->toWorld({});
	_localNormal = Mat22(-_colliderA->attachedObj().rot()) * normal;
	_localPA = _colliderA->toLocal(pA);
	_localPB = _colliderB->toLocal(pB);
	_depth = Vec2::dot(normal, pA - pB);
	_isA = true;
}
void Collision::circleEdge(const Vec2& normal)
{
	Vec2 pA, pB;

	if (_colliderA->isCircle())
	{
		auto [p1, p2] = _colliderB->edge(normal * -1.0f);
		Line line(p1, p2);

		pA = _colliderA->supportPoint(normal, false);
		pB = line.project(pA);
		_localNormal = Mat22(-_colliderB->attachedObj().rot()) * normal;
		_isA = false;
	}
	else
	{
		auto [p1, p2] = _colliderA->edge(normal);
		Line line(p1, p2);

		pB = _colliderB->supportPoint(normal * -1.0f, false);
		pA = line.project(pB);
		_localNormal = Mat22(-_colliderA->attachedObj().rot()) * normal;
		_isA = true;
	}
	_normal = normal;
	_tangent = Vec2::cross(normal, 1.0f);
	_localPA = _colliderA->toLocal(pA);
	_localPB = _colliderB->toLocal(pB);
	_rA = pA - _colliderA->toWorld({});
	_rB = pB - _colliderB->toWorld({});
	_depth = Vec2::dot(normal, pA - pB);
}
bool Collision::polygonPolygon(const Vec2& normal, bool isEdgeA)
{
	Vec2 ref[2], inc[2];
	Vec2 pA, pB;
	
	if (isEdgeA)
	{
		std::tie(ref[0], ref[1]) = _colliderA->edge(normal);
		std::tie(inc[0], inc[1]) = _colliderB->edge(normal * -1.0f);
		_localNormal = Mat22(-_colliderA->attachedObj().rot()) * normal;
		_isA = true;
	}
	else
	{
		std::tie(ref[0], ref[1]) = _colliderB->edge(normal * -1.0f);
		std::tie(inc[0], inc[1]) = _colliderA->edge(normal);
		_localNormal = Mat22(-_colliderB->attachedObj().rot()) * normal;
		_isA = false;
	}

	// clipping
	for (int i = 0; i < 2; ++i)
	{
		Line line(ref[i], ref[(i == 0 ? 1 : 0)]);
		Line nLine = line.normalLine(ref[i]);
		Line incLine(inc[0], inc[1]);
		
		for (int j = 0; j < 2; ++j)
			if (nLine.isAbove(inc[j]))
				inc[j] = Line::crossing(nLine, incLine);
	}
	// remove points above reference face
	{
		Line line(ref[0], ref[1]);
		int cnt = 0;

		for (int i = 0; i < 2; ++i)
		{
			if (!line.isAbove(inc[i]) || line.squaredDistanceFrom(inc[i]) < (MARGIN * MARGIN * 4.0f))
			{
				pA += isEdgeA ? line.project(inc[i]) : inc[i];
				pB += isEdgeA ? inc[i] : line.project(inc[i]);
				++cnt;
			}
		}
		if (cnt == 0)
		{
			if (line.squaredDistanceFrom(inc[0]) < line.squaredDistanceFrom(inc[1]))
			{
				pA = isEdgeA ? line.project(inc[0]) : inc[0];
				pB = isEdgeA ? inc[0] : line.project(inc[0]);
			}
			else
			{
				pA = isEdgeA ? line.project(inc[1]) : inc[1];
				pB = isEdgeA ? inc[1] : line.project(inc[1]);
			}
			cnt = 1;
		}
		pA /= static_cast<float>(cnt);
		pB /= static_cast<float>(cnt);
	}
	_normal = normal;
	_tangent = Vec2::cross(normal, 1.0f);
	_localPA = _colliderA->toLocal(pA);
	_localPB = _colliderB->toLocal(pB);
	_rA = pA - _colliderA->toWorld({});
	_rB = pB - _colliderB->toWorld({});
	_depth = Vec2::dot(normal, pA - pB);
	return true;
}
void Collision::invalidate()
{
	Collider* colA = _colliderA;
	Collider* colB = _colliderB;
	Object& objA = colA->attachedObj();
	Object& objB = colB->attachedObj();
	Collision tmp = *this;

	_colliderA = _colliderB = nullptr;
	if (!_evtCalled)
		return;

	if (_color != -1)
	{
		objA._colorSet &= ~(1 << _color);
		objB._colorSet &= ~(1 << _color);
	}
	std::erase(colA->_overlapped, colB);
	std::erase(colB->_overlapped, colA);

	if (_isTrigger)
	{
		objA.onTriggerExit(colA, colB);
		objB.onTriggerExit(colB, colA);
	}
	else
	{
		objA.onCollisionExit(&tmp, colA, colB);
		objB.onCollisionExit(&tmp, colB, colA);
	}
}
void Collision::fill(FastVector<Vec2>& points)
{
	static const Vec2 v[7] = { {1.0f, -1.0f}, {0.0f,-1.0f}, {-1.0f, -1.0f}, {-1.0f,0.0f},
								{-1.0f, 1.0f}, {0.0f, 1.0f}, {1.0f, 1.0f} };

	for (int i = 0; i < 7; ++i)
	{
		bool valid = true;
		Vec2 p = _colliderA->supportPoint(v[i], true) - _colliderB->supportPoint(v[i] * -1, true);
		for (int j = 0; j < points.size(); ++j)
			if (points[j] == p)
			{
				valid = false;
				break;
			}
		if (!valid)
			continue;
		if (points.size() == 2)
		{
			Line line(points[0], points[1]);
			if (line.isPointOnTheLine(p))
				continue;
		}
		points.push_back(p);
		if (points.size() == 3)
			return;
	}
}
#pragma endregion