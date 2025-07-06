#pragma once

class Collision;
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
	virtual void start() {}
	virtual void update(float dt) {}
	virtual void onEnable() {}
	virtual void onDisable() {}
	virtual void onCollisionEnter(Collision* c, Collider* my, Collider* other) {}
	virtual void onCollisionStay(Collision* c, Collider* my, Collider* other) {}
	virtual void onCollisionExit(Collision* c, Collider* my, Collider* other) {}
	virtual void onTriggerEnter(Collider* my, Collider* other) {}
	virtual void onTriggerStay(Collider* my, Collider* other) {}
	virtual void onTriggerExit(Collider* my, Collider* other) {}


	Object& _obj;
private:
	bool _isFirstFrame = true;
	bool _enabled = true;
};