#pragma once
class Body;
class Collider
{
public:
	virtual ~Collider() = default;
protected:
	Body& _body;
	bool _isTrigger = false;
};