#pragma once
#include "SquareInfo.h"
enum PBDirection
{
	NORTH, //Up
	EAST, //Right
	SOUTH, //Down
	WEST //Left
};

enum PBColor
{
	RED,
	BLUE,
	WHITE
};

class RobotInfo
{
public:
	bool robotPresent;

	PBColor color; //Robot Color
	
};