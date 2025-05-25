#pragma once

class Collider;
class Object;
class Component
{
	friend class Object;
public:
	Component(Object* obj) : _obj(*obj) {}
	virtual ~Component() = default;
	bool enabled() const { return _enabled; }
	void enabled(bool flag);
protected:
	virtual void update(float dt) {}
	virtual void onEnable() {}
	virtual void onDisable() {}
	virtual void onCollisionEnter(Collider* my, Collider* other) {}
	virtual void onCollisionStay(Collider* my, Collider* other) {}
	virtual void onCollisionExit(Collider* my, Collider* other) {}
	virtual void onTriggerEnter(Collider* my, Collider* other) {}
	virtual void onTriggerStay(Collider* my, Collider* other) {}
	virtual void onTriggerExit(Collider* my, Collider* other) {}


	Object& _obj;
private:
	bool _enabled = true;
};