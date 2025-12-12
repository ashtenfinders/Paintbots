#pragma once
#include "RobotInfo.h"
enum PBSquareContent
{
	EMPTY,
	ROCK,
	FOG,
	ROCKFOG,
	WALL
};



class SquareInfo
{
public:
	PBSquareContent content;
	PBColor color;
	RobotInfo robot;
};
