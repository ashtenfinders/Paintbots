#pragma once
#include "BoardSquare.h"
#include "InternalBoardSquare.h"
class ExternalBoardSquare : public BoardSquare
{

public:
	ExternalBoardSquare(const InternalBoardSquare& internalSquare);

	
	SquareInfo getSquareInfo() const override;
	RobotInfo getRobotInfo() const override;

private:
	SquareInfo visibleInfo;
};

