#include "pch.h"
#include "Body.h"

Body::Body(const BodyType& type) : _type(type)
{
}
Body::~Body()
{
	for (Collider* collider : _colliders)
		delete collider;
}
void Body::addCollider(Collider* collider)
{
	_colliders.push_back(collider);
}
void Body::removeCollider(Collider* collider)
{
	auto it = std::find(_colliders.begin(), _colliders.end(), collider);
	if (it == _colliders.end())
		throw std::runtime_error("you try to remove non-existent collider");
	_colliders.erase(it);
}