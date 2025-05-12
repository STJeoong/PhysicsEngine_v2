#include "pch.h"
#include "Object.h"

Object::Object(const ObjectType& type) : _objType(type)
{
}
Object::~Object()
{
	for (Collider* collider : _colliders)
		delete collider;
}
void Object::addCollider(Collider* collider)
{
	_colliders.push_back(collider);
}
void Object::removeCollider(Collider* collider)
{
	auto it = std::find(_colliders.begin(), _colliders.end(), collider);
	if (it == _colliders.end())
		throw std::runtime_error("you try to remove non-existent collider");
	_colliders.erase(it);
}