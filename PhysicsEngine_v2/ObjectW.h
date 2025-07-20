#pragma once
#include "Vec2W.h"
#include "Mat22W.h"
struct ObjectW
{
	Vec2W linearV;
	FloatW angularV;
	Vec2W pos;
	FloatW rot;
};