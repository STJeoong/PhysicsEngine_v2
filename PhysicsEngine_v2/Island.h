#pragma once
#include <vector>
#include "Collision.h"

class Object;
class Island
{
	friend class World;
public:
	void update(const Vec2& gravity, float dt, int vIter, int pIter);
private:
	void integrateVelocity(const Vec2& gravity, float dt);
	void integratePosition(float dt);

	int _id = -1;
	bool _isInvalid = false;
	std::vector<Object*> _objs;
	std::vector<Collision> _collisions;
	bool _maySplit = false;
	bool _split = false;
};