#include "pch.h"
#include "Object.h"
#include "Component.h"
#include "Collider.h"
#include "World.h"
#include "TJPMath.h"

#pragma region public
Object::Object(World* world, const BodyDef& def, const Vec2& pos, float rot)
	: _world(*world), _type(def.type), _flags(def.flags), _pos(pos), _rot(rot) {}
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
	_world.remove(collider);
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
			for (Collider* collider : _colliders)
				_world.add(collider);
			comp->onEnable();
		}
		else
		{
			for (Collider* collider : _colliders)
				_world.remove(collider);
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
		{
			if (comp->_isFirstFrame)
			{
				comp->_isFirstFrame = false;
				comp->start();
			}
			else
				comp->update(dt);
		}

	if (_oldPos == _pos && std::abs(_oldRot - _rot) <= EPSILON)
		return;

	Vec2 displacement = _pos - _oldPos;
	for (Collider* collider : _colliders)
	{
		const AABB& oldAABB = collider->aabb();
		collider->updateAABB();
		const AABB& newAABB = collider->aabb();
		AABB combined = oldAABB + newAABB;
		_world.move(collider, combined, displacement);
	}

	_oldPos = _pos;
	_oldRot = _rot;
}
void Object::onCollisionEnter(Collision* c, Collider* my, Collider* other)
{
	for (Component* comp : _components)
		if (comp->enabled())
			comp->onCollisionEnter(c, my, other);
}
void Object::onCollisionStay(Collision* c, Collider* my, Collider* other)
{
	for (Component* comp : _components)
		if (comp->enabled())
			comp->onCollisionStay(c, my, other);
}
void Object::onCollisionExit(Collision* c, Collider* my, Collider* other)
{
	for (Component* comp : _components)
		if (comp->enabled())
			comp->onCollisionExit(c, my, other);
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