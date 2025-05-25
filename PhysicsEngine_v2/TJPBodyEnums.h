#pragma once

enum class BodyType
{
	STATIC,
	KINEMATIC,
	DYNAMIC
};
enum class BodyFlag
{
	FIXED_ROTATION = 0x01,
	BULLET = 0x02
};