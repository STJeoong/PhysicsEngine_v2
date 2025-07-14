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
	for (int i = 0; i < 2; ++i)
	{
		_contacts[i]._colliderA = _colliderA;
		_contacts[i]._colliderB = _colliderB;
	}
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
void Collision::preSolve()
{
	if (_isTrigger)
		return;
	for (int i = 0; i < _size; ++i)
	{
		_contacts[i].warmStart();
		_contacts[i].computeInitialValues(_bounciness, _bouncinessThreshold);
	}
}
void Collision::solveVelocityConstraint()
{
	if (_isTrigger)
		return;
	for (int i = 0; i < _size; ++i)
		_contacts[i].solveVelocityConstraint(_friction);
}
void Collision::solvePositionConstraint()
{
	if (_isTrigger)
		return;
	for (int i = 0; i < _size; ++i)
		_contacts[i].solvePositionConstraint();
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
		Vec2 pA = _colliderA->supportPoint(dir);
		Vec2 pB = _colliderB->supportPoint(dir * -1.0f);
		float depth = Vec2::dot(dir, pA - pB);
		if (depth < 0.0f)
			return false;
		if (_isTrigger)
			return true;
		this->generateContact(dir.normalized());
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
		this->epa(points);
	}
	_bounciness = std::max(_colliderA->bounciness(), _colliderB->bounciness());
	_bouncinessThreshold = std::min(_colliderA->bouncinessThreshold(), _colliderB->bouncinessThreshold());
	_friction = std::sqrtf(_colliderA->friction() * _colliderB->friction());
	return true;
}
//bool Collision::narrowPhase()
//{
//	if (!this->sat())
//		return false;
//	_bounciness = std::max(_colliderA->bounciness(), _colliderB->bounciness());
//	_bouncinessThreshold = std::min(_colliderA->bouncinessThreshold(), _colliderB->bouncinessThreshold());
//	_friction = std::sqrtf(_colliderA->friction() * _colliderB->friction());
//	return true;
//}
//bool Collision::sat()
//{
//	static FastVector<Vec2> axes(20);
//	bool isCircleA = _colliderA->isCircle();
//	bool isCircleB = _colliderB->isCircle();
//	Vec2 cA = _colliderA->toWorld({});
//	Vec2 cB = _colliderB->toWorld({});
//	int pointCntA = _colliderA->pointCount(), pointCntB = _colliderB->pointCount();
//
//	if (isCircleA && isCircleB)
//	{
//		Vec2 dir = cB - cA;
//		Vec2 pA = _colliderA->supportPoint(dir);
//		Vec2 pB = _colliderB->supportPoint(dir * -1.0f);
//		float depth = Vec2::dot(dir, pA - pB);
//		if (depth < 0.0f)
//			return false;
//		this->generateContact(dir.normalized(), true, true, false, false);
//		return true;
//	}
//
//	// input axis
//	axes.clear();
//	for (int i = 0; i < pointCntA; ++i)
//	{
//		Vec2 p1 = _colliderA->point(i);
//		Vec2 p2 = _colliderA->point((i + 1) % pointCntA);
//		Vec2 edge = p2 - p1;
//
//		axes.push_back(Vec2(-edge.y, edge.x).normalized());
//	}
//	for (int i = 0; i < pointCntB; ++i)
//	{
//		Vec2 p1 = _colliderB->point(i);
//		Vec2 p2 = _colliderB->point((i + 1) % pointCntB);
//		Vec2 edge = p2 - p1;
//
//		axes.push_back(Vec2(-edge.y, edge.x).normalized());
//	}
//
//
//	// SAT
//	float minOverlap = FLT_MAX;
//	Vec2 normal;
//	bool isEdgeA = false, isEdgeB = false;
//	for (int i = 0; i < axes.size(); ++i)
//	{
//		auto [minA, maxA] = _colliderA->project(axes[i]);
//		auto [minB, maxB] = _colliderB->project(axes[i]);
//		float overlap = std::min(maxA, maxB) - std::max(minA, minB);
//		bool contain = (minA >= minB && maxA <= maxB) || (minB >= minA && maxB <= maxA);
//
//		if (overlap < 0.0f)
//			return false;
//		if (overlap < minOverlap)
//		{
//			minOverlap = overlap;
//			normal = axes[i];
//			if (i < pointCntA)
//			{
//				isEdgeA = true;
//				isEdgeB = false;
//			}
//			else
//			{
//				isEdgeA = false;
//				isEdgeB = true;
//			}
//		}
//		else if (overlap == minOverlap && contain)
//		{
//
//		}
//	}
//	if (Vec2::dot(normal, cB - cA) < 0.0f)
//		normal *= -1.0f;
//	this->generateContact(normal, isCircleA, isCircleB, isEdgeA, isEdgeB);
//	return true;
//}
bool Collision::gjk(FastVector<Vec2>& points)
{
	Vec2 supportVec = { 1.0f,0.0f };

	points.push_back(_colliderA->supportPoint(supportVec) - _colliderB->supportPoint(supportVec * -1));
	supportVec = points[0] * -1;
	if (supportVec.x == 0.0f && supportVec.y == 0.0f)
		return true;

	points.push_back(_colliderA->supportPoint(supportVec) - _colliderB->supportPoint(supportVec * -1));
	if (Vec2::dot(supportVec, points[1]) < 0.0f)
		return false;
	supportVec = Vec2::cross(Vec2::cross(points[1] - points[0], supportVec), points[1] - points[0]);
	if (supportVec.x == 0.0f && supportVec.y == 0.0f)
		return true;

	points.push_back(_colliderA->supportPoint(supportVec) - _colliderB->supportPoint(supportVec * -1));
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
			points[2] = _colliderA->supportPoint(supportVec) - _colliderB->supportPoint(supportVec * -1.0f);
			if (points[2] == points[0] || points[2] == points[1])
				return false;
			continue;
		}
		v = Vec2::cross(Vec2::cross(CB, CA), CA);
		if (Vec2::dot(v, CO) > 0.0f) // check Rac
		{
			supportVec = v;
			points[1] = points[2];
			points[2] = _colliderA->supportPoint(supportVec) - _colliderB->supportPoint(supportVec * -1.0f);
			if (points[2] == points[0] || points[2] == points[1])
				return false;
			continue;
		}
		return true;
	}
}
void Collision::epa(FastVector<Vec2>& points)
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

		Vec2 p = _colliderA->supportPoint(supportVec) - _colliderB->supportPoint(supportVec * -1);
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
	this->generateContact(supportVec.normalized());
}
void Collision::generateContact(const Vec2& normal)
{
	bool isEdgeA = _colliderA->isPerpendicularToEdge(normal);
	bool isEdgeB = _colliderB->isPerpendicularToEdge(normal);
	bool isCircleA = _colliderA->isCircle();
	bool isCircleB = _colliderB->isCircle();

	if (isCircleA && isCircleB) // circle & circle
		this->circleCircle(normal);
	else if ((isCircleA && isEdgeB) || (isCircleB && isEdgeA)) // circle & edge
		this->circleEdge(normal);
	else if ((isCircleA && !isEdgeB) || (isCircleB && !isEdgeA)) // circle & point
		this->circlePoint(normal);
	else // clipping method
		this->polygonPolygon(normal, isEdgeA);
}
//void Collision::generateContact(const Vec2& normal, bool isCircleA, bool isCircleB, bool isEdgeA, bool isEdgeB)
//{
//	if (isCircleA && isCircleB) // circle & circle
//		this->circleCircle(normal);
//	else if ((isCircleA && isEdgeB) || (isCircleB && isEdgeA)) // circle & edge
//		this->circleEdge(normal);
//	else // clipping method
//		this->polygonPolygon(normal, isEdgeA);
//}
void Collision::circleCircle(const Vec2& normal)
{
	if (_size == 1)
	{
		_contacts[0].update();
		_contacts[0]._tangent = Vec2::cross(_contacts[0]._normal, 1.0f);
		return;
	}
	_size = 1;
	Vec2 pA = _colliderA->supportPoint(normal);
	Vec2 pB = _colliderB->supportPoint(normal * -1.0f);
	_contacts[0]._isCircleA = true;
	_contacts[0]._isCircleB = true;
	_contacts[0]._normal = normal;
	_contacts[0]._tangent = Vec2::cross(normal, 1.0f);
	_contacts[0]._rA = pA - _colliderA->toWorld({});
	_contacts[0]._rB = pB - _colliderB->toWorld({});
}
void Collision::circleEdge(const Vec2& normal)
{
	uint8_t key = 0;
	Vec2 pA, pB;

	_size = 1;
	_contacts[0]._normal = normal;
	_contacts[0]._tangent = Vec2::cross(normal, 1.0f);
	if (_colliderA->isCircle())
	{
		uint8_t edgeIdx = _colliderB->edgeIdx(normal * -1.0f);
		Vec2 p1 = _colliderB->point(edgeIdx);
		Vec2 p2 = _colliderB->point((edgeIdx + 1) % _colliderB->pointCount());
		Line line(p1, p2);

		pA = _colliderA->supportPoint(normal);
		pB = line.project(pA);
		key = (1 << 3) | edgeIdx;
		_contacts[0]._isCircleA = true;
		_contacts[0]._isEdgeB = true;
		_contacts[0]._localNormal = Mat22(-_colliderB->attachedObj().rot()) * normal;
	}
	else
	{
		uint8_t edgeIdx = _colliderA->edgeIdx(normal);
		Vec2 p1 = _colliderA->point(edgeIdx);
		Vec2 p2 = _colliderA->point((edgeIdx + 1) % _colliderA->pointCount());
		Line line(p1, p2);

		pB = _colliderB->supportPoint(normal * -1.0f);
		pA = line.project(pB);
		key = (1 << 7) | (edgeIdx << 4);
		_contacts[0]._isCircleB = true;
		_contacts[0]._isEdgeA = true;
		_contacts[0]._localNormal = Mat22(-_colliderA->attachedObj().rot()) * normal;
	}
	_contacts[0]._localPA = _colliderA->toLocal(pA);
	_contacts[0]._localPB = _colliderB->toLocal(pB);
	_contacts[0]._rA = pA - _colliderA->toWorld({});
	_contacts[0]._rB = pB - _colliderB->toWorld({});

	if (key != _contacts[0]._key)
	{
		_contacts[0]._normalImpulse = _contacts[0]._tangentImpulse = 0.0f;
		_contacts[0]._key = key;
	}
}
void Collision::circlePoint(const Vec2& normal)
{
	uint8_t key = 0;
	Vec2 pA, pB;

	_size = 1;
	_contacts[0]._normal = normal;
	_contacts[0]._tangent = Vec2::cross(normal, 1.0f);
	if (_colliderA->isCircle())
	{
		uint8_t pointIdx = _colliderB->pointIdx(normal * -1.0f);

		pA = _colliderA->supportPoint(normal);
		pB = _colliderB->point(pointIdx);
		key = pointIdx;
		_contacts[0]._isCircleA = true;
		_contacts[0]._isEdgeB = false;
		_contacts[0]._localNormal = Mat22(-_colliderA->attachedObj().rot()) * normal;
	}
	else
	{
		uint8_t pointIdx = _colliderA->pointIdx(normal);

		pA = _colliderA->point(pointIdx);
		pB = _colliderB->supportPoint(normal * -1.0f);
		key = pointIdx << 4;
		_contacts[0]._isCircleB = true;
		_contacts[0]._isEdgeA = false;
		_contacts[0]._localNormal = Mat22(-_colliderB->attachedObj().rot()) * normal;
	}
	_contacts[0]._localPA = _colliderA->toLocal(pA);
	_contacts[0]._localPB = _colliderB->toLocal(pB);
	_contacts[0]._rA = pA - _colliderA->toWorld({});
	_contacts[0]._rB = pB - _colliderB->toWorld({});

	if (key != _contacts[0]._key)
	{
		_contacts[0]._normalImpulse = _contacts[0]._tangentImpulse = 0.0f;
		_contacts[0]._key = key;
	}
}
void Collision::polygonPolygon(const Vec2& normal, bool isEdgeA)
{
	Contact contacts[2];
	int size = 0;
	uint8_t edgeIdxA = _colliderA->edgeIdx(normal);
	uint8_t edgeIdxB = _colliderB->edgeIdx(normal * -1.0f);
	Vec2 ref[2], inc[2];
	
	for (int i = 0; i < 2; ++i)
	{
		contacts[i]._colliderA = _colliderA;
		contacts[i]._colliderB = _colliderB;
		contacts[i]._normal = normal;
		contacts[i]._tangent = Vec2::cross(normal, 1.0f);
	}
	if (isEdgeA)
	{
		ref[0] = _colliderA->point(edgeIdxA);
		ref[1] = _colliderA->point((edgeIdxA + 1) % _colliderA->pointCount());
		inc[0] = _colliderB->point(edgeIdxB);
		inc[1] = _colliderB->point((edgeIdxB + 1) % _colliderB->pointCount());

		for (int i = 0; i < 2; ++i)
			contacts[i]._key = (1 << 7) | (edgeIdxA << 4) | ((edgeIdxB + i) % _colliderB->pointCount());
		contacts[0]._localNormal = contacts[1]._localNormal = Mat22(-_colliderA->attachedObj().rot()) * normal;
		contacts[0]._isEdgeA = contacts[1]._isEdgeA = true;
	}
	else
	{
		ref[0] = _colliderB->point(edgeIdxB);
		ref[1] = _colliderB->point((edgeIdxB + 1) % _colliderB->pointCount());
		inc[0] = _colliderA->point(edgeIdxA);
		inc[1] = _colliderA->point((edgeIdxA + 1) % _colliderA->pointCount());

		for (int i = 0; i < 2; ++i)
			contacts[i]._key = (((edgeIdxA + i) % _colliderA->pointCount()) << 4) | (1 << 3) | edgeIdxB;
		contacts[0]._localNormal = contacts[1]._localNormal = Mat22(-_colliderB->attachedObj().rot()) * normal;
		contacts[0]._isEdgeB = contacts[1]._isEdgeB = true;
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

		for (int i = 0; i < 2; ++i)
			if (!line.isAbove(inc[i]))
			{
				Vec2 pA, pB;
				if (isEdgeA)
				{
					pA = line.project(inc[i]);
					pB = inc[i];
				}
				else
				{
					pA = inc[i];
					pB = line.project(inc[i]);
				}
				contacts[size]._localPA = _colliderA->toLocal(pA);
				contacts[size]._localPB = _colliderB->toLocal(pB);
				contacts[size]._rA = pA - _colliderA->toWorld({});
				contacts[size]._rB = pB - _colliderB->toWorld({});
				++size;
			}
	}

	for (int i = 0; i < size; ++i)
		for (int j = 0; j < _size; ++j)
			if (contacts[i]._key == _contacts[j]._key)
			{
				contacts[i]._normalImpulse = _contacts[j]._normalImpulse;
				contacts[i]._tangentImpulse = _contacts[j]._tangentImpulse;
			}
	for (int i = 0; i < size; ++i)
		_contacts[i] = contacts[i];
	_size = size;
}
void Collision::invalidate()
{
	Collider* colA = _colliderA;
	Collider* colB = _colliderB;
	Object& objA = colA->attachedObj();
	Object& objB = colB->attachedObj();

	_colliderA = _colliderB = nullptr;
	if (!_evtCalled)
		return;

	std::erase(colA->_overlapped, colB);
	std::erase(colB->_overlapped, colA);

	if (_isTrigger)
	{
		objA.onTriggerExit(colA, colB);
		objB.onTriggerExit(colB, colA);
	}
	else
	{
		objA.onCollisionExit(this, colA, colB);
		objB.onCollisionExit(this, colB, colA);
	}
}
void Collision::fill(FastVector<Vec2>& points)
{
	static const Vec2 v[7] = { {1.0f, -1.0f}, {0.0f,-1.0f}, {-1.0f, -1.0f}, {-1.0f,0.0f},
								{-1.0f, 1.0f}, {0.0f, 1.0f}, {1.0f, 1.0f} };

	for (int i = 0; i < 7; ++i)
	{
		bool valid = true;
		Vec2 p = _colliderA->supportPoint(v[i]) - _colliderB->supportPoint(v[i] * -1);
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