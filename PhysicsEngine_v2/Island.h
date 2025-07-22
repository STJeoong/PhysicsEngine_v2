#pragma once
#include <vector>
#include "Collision.h"
#include "CollisionW.h"

class Object;
class Island
{
	friend class World;
public:
	void update(const Vec2& gravity, float dt, int subStep);
private:
	void integrateVelocity(const Vec2& gravity, float dt);
	void integratePosition(float dt);
	void groupByColor(float dt, float hertz);

	int _id = -1;
	bool _isInvalid = false;
	bool _maySplit = false;
	bool _split = false;

	std::vector<Object*> _objs;
	std::vector<Collision> _collisions;
	std::vector<CollisionW> _collisionWs;
	CollisionW _tmpCW[MAX_COLOR];
	std::vector<Collision*> _overflows;
};