#pragma once
class Object;
class Collider
{
public:
	virtual ~Collider() = default;
protected:
	Object& _obj;
	bool _isTrigger = false;
};