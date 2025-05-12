#pragma once
#include <vector>
#include "Vec2.h"
class Object;
class World
{
public:
	~World();
	void add(Object* obj);
	void remove(Object* obj);
	void update(float dt, int vIter, int pIter);
	void gravity(const Vec2& newGravity);
private:
	void integrateVelocity(float dt);

	Vec2 _gravity;
	std::vector<Object*> _objs;
};