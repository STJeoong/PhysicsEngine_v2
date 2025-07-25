#pragma once
#include <vector>
#include <concepts>
#include "Vec2.h"
#include "TJPBodyStructs.h"
#include "World.h"
#include "Collider.h"


class Island;
class Component;
class Collision;
class Object
{
	friend class Collision;
	friend class CollisionW;
	friend class World;
	friend class Island;
public:
	Object(World* world, const BodyDef& def, const Vec2& pos, float rot);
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
	const Vec2& pos() const { return _pos; }
	float rot() const { return _rot; }
	const Vec2& linearV() const { return _linearV; }
	float angularV() const { return _angularV; }
	void linearV(const Vec2& v) { _linearV = v; }
	void angularV(float v) { _angularV = v; }
protected:
	virtual void update(float dt);
	virtual void onCollisionEnter(Collision* c, Collider* my, Collider* other);
	virtual void onCollisionStay(Collision* c, Collider* my, Collider* other);
	virtual void onCollisionExit(Collision* c, Collider* my, Collider* other);
	virtual void onTriggerEnter(Collider* my, Collider* other);
	virtual void onTriggerStay(Collider* my, Collider* other);
	virtual void onTriggerExit(Collider* my, Collider* other);
private:
	void resetMassData();

	World& _world;
	Island* _island = nullptr;
	bool _active = true;
	std::vector<Component*> _components;
	std::vector<Collider*> _colliders;

	uint32_t _colorSet = 0;
	BodyType _type = BodyType::STATIC;
	bool _awake = true;
	uint8_t _flags = 0;
	float _gravityScale = 1.0f;
	float _invM = 0.0f;
	float _invI = 0.0f;

	// objState for SIMD
	Vec2 _pos = {};
	float _rot = 0.0f;
	Vec2 _linearV = {};
	float _angularV = 0.0f;
	//

	Vec2 _force = {};
	float _torque = 0.0f;

	Vec2 _oldPos = {};
	float _oldRot = 0.0f;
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
inline T* Object::addCollider(Args&& ...args)
{
	T* ret = new T(this, std::forward<Args>(args)...);
	Collider* collider = ret;

	collider->update();
	_world.add(ret);
	_colliders.push_back(ret);
	this->resetMassData();
	return ret;
}