#include "pch.h"
#include "Collider.h"
#include "Object.h"
#include "TJPMath.h"
#include "World.h"

Collider::Collider(Object* obj, World* world) : _attachedObj(*obj)
{
    world->add(this);
}
Vec2 Collider::toLocal(const Vec2& p) const
{
    Vec2 v = p - _attachedObj.pos();
    return Mat22(-_attachedObj.rot()) * v - _offset;
}
Vec2 Collider::toWorld(const Vec2& p) const
{
    Vec2 v = _offset + p;
    return _attachedObj.pos() + Mat22(_attachedObj.rot()) * v;
}