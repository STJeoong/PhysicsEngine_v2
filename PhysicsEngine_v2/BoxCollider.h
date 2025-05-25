#pragma once
#include "Vec2.h"
#include "Collider.h"
#include "TJPBodyStructs.h"
class BoxCollider : public Collider
{
public:
	BoxCollider(Object* obj, const BoxDef& def);
private:
	Vec2 _fullSize = {};
};