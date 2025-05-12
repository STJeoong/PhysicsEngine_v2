#pragma once
#include <vector>
#include "Vec2.h"
class Body;
class World
{
public:
	~World();
	void add(Body* body);
	void remove(Body* body);
	void update(float dt, int vIter, int pIter);
	void gravity(const Vec2& newGravity);
private:
	void integrateVelocity(float dt);

	Vec2 _gravity;
	std::vector<Body*> _bodies;
};