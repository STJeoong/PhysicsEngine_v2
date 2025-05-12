#pragma once
#include <nlohmann/json.hpp>
struct DemoConfig
{
	std::string program;
	int width;
	int height;
	int vIter;
	int pIter;
	int fps;
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(DemoConfig, program, width, height, vIter, pIter, fps)