#include "pch.h"
#include "Collision.h"
#include "Collider.h"
#include "Object.h"
#include "LayerFilter.h"
#include "AABB.h"

#pragma region public
Collision::Collision(Collider* colliderA, Collider* colliderB) : _colliderA(colliderA), _colliderB(colliderB)
{
	if (!this->narrowPhase())
	{
		_colliderA = _colliderB = nullptr;
		return;
	}

	Object& objA = _colliderA->attachedObj();
	Object& objB = _colliderB->attachedObj();
	if (_colliderA->isTrigger() || _colliderB->isTrigger())
	{
		_isTrigger = true;
		objA.onTriggerEnter(_colliderA, _colliderB);
		objB.onTriggerEnter(_colliderB, _colliderA);
	}
	else
	{
		objA.onCollisionEnter(this, _colliderA, _colliderB);
		objB.onCollisionEnter(this, _colliderB, _colliderA);
	}
}
bool Collision::isInvalid() const { return _colliderA == nullptr || _colliderB == nullptr; }
#pragma endregion



#pragma region private
void Collision::init()
{
	if (_isTrigger)
		return;
	for (int i = 0; i < _size; ++i)
	{
		_contacts[i].warmStart();
		_contacts[i].computeInitialValues(_bounciness, _bouncinessThreshold);
	}
}
void Collision::update()
{
	if (_colliderA == nullptr || _colliderB == nullptr)
		return;

	Object& objA = _colliderA->attachedObj();
	Object& objB = _colliderB->attachedObj();
	const AABB& aabbA = _colliderA->aabb();
	const AABB& aabbB = _colliderB->aabb();
	if (!LayerFilter::detectable(_colliderA->layer(), _colliderB->layer()) || &objA == &objB || !aabbA.overlaps(aabbB) ||
		((!_colliderA->isTrigger() && !_colliderB->isTrigger()) && (objA.type() != BodyType::DYNAMIC && objB.type() != BodyType::DYNAMIC)) ||
		((_colliderA->isTrigger() || _colliderB->isTrigger()) && (objA.type() == BodyType::STATIC && objB.type() == BodyType::STATIC)) ||
		!this->narrowPhase())
	{
		this->invalidate();
		return;
	}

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
void Collision::invalidate()
{
	Collider* colA = _colliderA;
	Collider* colB = _colliderB;
	Object& objA = colA->attachedObj();
	Object& objB = colB->attachedObj();

	_colliderA = _colliderB = nullptr;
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
bool Collision::narrowPhase()
{
	static FastVector<Vec2> points(50);

	points.clear();
	if (!this->gjk(points))
		return false;
	if (points.size() < 3)
		this->fill(points);
	this->epa(points);
	_bounciness = std::max(_colliderA->bounciness(), _colliderB->bounciness());
	_bouncinessThreshold = std::min(_colliderA->bouncinessThreshold(), _colliderB->bouncinessThreshold());
	_friction = std::sqrtf(_colliderA->friction() * _colliderB->friction());
	return true;
}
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
	if (Vec2::dot(supportVec, points[2]) < 0.0f)
		return false;
	Vec2 CA = points[0] - points[2];
	Vec2 CB = points[1] - points[2];
	Vec2 CO = points[2] * -1;
	Vec2 v = Vec2::cross(Vec2::cross(CA, CB), CB);
	if (Vec2::dot(v, CO) > 0.0f)
		return false;
	v = Vec2::cross(Vec2::cross(CB, CA), CA);
	if (Vec2::dot(v, CO) > 0.0f)
		return false;
	return true;
}
void Collision::epa(FastVector<Vec2>& points)
{
	static FastMinHeap<std::tuple<float, int, int>> pq(50);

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
	{
		if (_size != 0)
		{
			_contacts[0].update();
			return;
		}
		_size = 1;
		_contacts[0] = {};
		_contacts[0]._colliderA = _colliderA;
		_contacts[0]._colliderB = _colliderB;
		_contacts[0]._isCircleA = isCircleA;
		_contacts[0]._isCircleB = isCircleB;
		_contacts[0]._normal = normal;
	}
	else if ((isCircleA && isEdgeB) || (isCircleB && isEdgeA)) // circle & edge
	{
		// circle의 접점을 edge에 projection
		Contact c = {};
		// TODO
		if (_size != 0 && _contacts[0] == c)
			return;
		_size = 1;
		_contacts[0] = c;
	}
	else if ((isCircleA && !isEdgeB) || (isCircleB && !isEdgeA)) // circle & point
	{
		// support point
		Contact c = {};
		// TODO
		if (_size != 0 && _contacts[0] == c)
			return;
		_size = 1;
		_contacts[0] = c;
	}
	else // clipping method
	{

	}
}
void Collision::fill(FastVector<Vec2>& points)
{
	static const Vec2 v[4] = { {1.0f, 0.0f}, {-1.0f,0.0f}, {0.0f, 1.0f}, {0.0f,-1.0f} };

	for (int i = 0; i < 4; ++i)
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