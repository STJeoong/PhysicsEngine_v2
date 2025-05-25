#include "pch.h"
#include "Object.h"
#include "Component.h"
#include "Collider.h"
#include "World.h"

#pragma region public
Object::Object(const BodyDef& def) : _type(def.type), _flags(def.flags) {}
Object::~Object()
{
	for (Component* comp : _components)
		delete comp;
	for (Collider* collider : _colliders)
		delete collider;
}
void Object::remove(Component* component)
{
	auto it = std::find(_components.begin(), _components.end(), component);
	if (it == _components.end())
		throw std::runtime_error("you try to remove non-existent component");
	delete component;
	_components.erase(it);
}
void Object::remove(Collider* collider)
{
	auto it = std::find(_colliders.begin(), _colliders.end(), collider);
	if (it == _colliders.end())
		throw std::runtime_error("you try to remove non-existent collider");
	_world->remove(collider);
	delete collider;
	_colliders.erase(it);
	this->resetMassData();
}
void Object::active(bool flag)
{
	if (_active == flag)
		return;
	_active = flag;
	for (Component* comp : _components)
	{
		if (!comp->enabled())
			continue;
		if (_active)
		{
			if (_world != nullptr)
				for (Collider* collider : _colliders)
					_world->add(collider);
			comp->onEnable();
		}
		else
		{
			if (_world != nullptr)
				for (Collider* collider : _colliders)
					_world->remove(collider);
			comp->onDisable();
		}
	}
}
#pragma endregion





#pragma region protected
void Object::update(float dt)
{
	for (Component* comp : _components)
		if (comp->enabled())
			comp->update(dt);
}
void Object::onCollisionEnter(Collider* my, Collider* other)
{
	for (Component* comp : _components)
		if (comp->enabled())
			comp->onCollisionEnter(my, other);
}
void Object::onCollisionStay(Collider* my, Collider* other)
{
	for (Component* comp : _components)
		if (comp->enabled())
			comp->onCollisionStay(my, other);
}
void Object::onCollisionExit(Collider* my, Collider* other)
{
	for (Component* comp : _components)
		if (comp->enabled())
			comp->onCollisionExit(my, other);
}
void Object::onTriggerEnter(Collider* my, Collider* other)
{
	for (Component* comp : _components)
		if (comp->enabled())
			comp->onTriggerEnter(my, other);
}
void Object::onTriggerStay(Collider* my, Collider* other)
{
	for (Component* comp : _components)
		if (comp->enabled())
			comp->onTriggerStay(my, other);
}
void Object::onTriggerExit(Collider* my, Collider* other)
{
	for (Component* comp : _components)
		if (comp->enabled())
			comp->onTriggerExit(my, other);
}
#pragma endregion




#pragma region private
void Object::resetMassData()
{
	Vec2 localCOM = {}; // 질량중심
	float mass = 0.0f, inertia = 0.0f;
	_invM = _invI = 0.0f;

	if (_type != BodyType::DYNAMIC)
		return;

	for (Collider* collider : _colliders)
	{
		if (collider->_density == 0.0f)
			continue;
		mass += collider->_mass;
		inertia += collider->_inertia;
		localCOM += collider->_offset * collider->_mass;
	}

	if (mass > 0.0f)
	{
		_invM = 1.0f / mass;
		localCOM *= _invM;
	}
	if (inertia > 0.0f && !this->fixedRot()) // 어차피 mass가 0이면 inertia도 0임
	{
		inertia -= localCOM.squaredLen() * mass;
		_invI = 1.0f / inertia;
	}
}
#pragma endregion