#pragma once
#include "Collider.h"
#include "TJPBodyStructs.h"
class CircleCollider : public Collider
{
public:
	CircleCollider(Object* obj, const CircleDef& def);
private:
	float _radius = 1.0f;
};