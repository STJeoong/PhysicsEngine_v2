#pragma once
#include <vector>
#include <concepts>
#include "Vec2.h"
#include "TJPBodyStructs.h"


class World;
class Component;
class Collider;
class Object
{
	friend class World;
public:
	Object(const BodyDef& def);
	virtual ~Object();
	template<typename T, typename... Args> requires std::derived_from<T, Component> && std::constructible_from<T, Object*, Args...>
	T* addComponent(Args&&... args);
	template<typename T> requires std::derived_from<T, Component>
	T* getComponent();
	void remove(Component* component);
	template<typename T, typename... Args> requires std::derived_from<T, Collider> && std::constructible_from<T, Object*, Args...>
	T* addCollider(Args&&... args);
	void remove(Collider* collider);
	BodyType type() const { return _type; }
	bool active() const { return _active; }
	void active(bool flag);
	float invM() const { return _invM; }
	float invI() const { return _invI; }
	bool fixedRot() const { return _flags & static_cast<uint8_t>(BodyFlag::FIXED_ROTATION); }
protected:
	virtual void update(float dt);
	virtual void onCollisionEnter(Collider* my, Collider* other);
	virtual void onCollisionStay(Collider* my, Collider* other);
	virtual void onCollisionExit(Collider* my, Collider* other);
	virtual void onTriggerEnter(Collider* my, Collider* other);
	virtual void onTriggerStay(Collider* my, Collider* other);
	virtual void onTriggerExit(Collider* my, Collider* other);
private:
	void resetMassData();

	bool _active = true;
	World* _world = nullptr;
	std::vector<Component*> _components;
	std::vector<Collider*> _colliders;

	BodyType _type = BodyType::STATIC;
	bool _awake = true;
	uint8_t _flags = 0;
	float _gravityScale = 1.0f;
	float _invM = 0.0f;
	float _invI = 0.0f;

	Vec2 _pos = {};
	Vec2 _force = {};
	float _torque = 0.0f;
	Vec2 _linearVelocity = {};
	float _angularVelocity = 0.0f;
};

template<typename T, typename ...Args> requires std::derived_from<T, Component> && std::constructible_from<T, Object*, Args...>
inline T* Object::addComponent(Args&& ...args)
{
	T* ret = new T(this, std::forward<Args>(args)...);
	_components.push_back(ret);
	return ret;
}
template<typename T> requires std::derived_from<T, Component>
inline T* Object::getComponent()
{
	T* ret = nullptr;
	for (Component* comp : _components)
		if ((ret = dynamic_cast<T*>(comp)) != nullptr)
			return ret;
	return nullptr;
}
template<typename T, typename ...Args> requires std::derived_from<T, Collider> && std::constructible_from<T, Object*, Args...>
inline T* Object::addCollider(Args && ...args)
{
	T* ret = new T(this, std::forward<Args>(args)...);
	_colliders.push_back(ret);
	this->resetMassData();
	return ret;
}