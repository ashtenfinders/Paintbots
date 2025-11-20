#pragma once
#include "BoardSquare.h"
class InternalBoardSquare : public BoardSquare
{

public:
	SquareInfo getSquareInfo() const override;
	RobotInfo getRobotInfo() const override;

};

