#pragma once
#include <stdint.h>
#include "Vec2.h"
#include "TJPBodyEnums.h"

struct BodyDef
{
	BodyType type;
	uint8_t flags;
};
struct BoxDef
{
	Vec2 offset = {};
	float density = 1.0f;
	float friction = 0.4f;
	float bounciness = 0.0f;
	float bouncinessThreshold = 5.0f;
	bool isTrigger = false;
	Vec2 halfSize = { 0.5f, 0.5f };
};
struct CircleDef
{
	Vec2 offset = {};
	float density = 1.0f;
	float friction = 0.4f;
	float bounciness = 0.0f;
	float bouncinessThreshold = 5.0f;
	bool isTrigger = false;
	float radius = 1.0f;
};