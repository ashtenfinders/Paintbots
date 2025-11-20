#pragma once
#include "SquareInfo.h"
#include "RobotInfo.h"
class BoardSquare
{
public:

	//=0 makes the method abstract along with the class! (Not implemented in this class but must be by derived classes!)
	virtual SquareInfo getSquareInfo() const = 0;
	//const means that this method can only access constant variables (in other words, no members of the class will be modified by this method!)
	virtual RobotInfo getRobotInfo() const = 0;


};

