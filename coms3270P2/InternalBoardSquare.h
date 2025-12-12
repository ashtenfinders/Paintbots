#pragma once
#include "BoardSquare.h"

class InternalBoardSquare : public BoardSquare
{

public:
	InternalBoardSquare();
	SquareInfo getSquareInfo() const override;
	RobotInfo getRobotInfo() const override;

	void setContent(PBSquareContent c);
	void setColor(PBColor c);
	void setRobot(bool, PBColor);


private:
	PBSquareContent content;
	PBColor squareColor;

	bool robotPresent;
	PBColor robotColor;
};

