#pragma once
#include <string>
#include "GameBoard.h"
#include "RobotMoveRequest.h"
using namespace std;
class RobotAgent
{
public:
	//Not sure yet whether these should all be private or public!!
	virtual string getAgentName() = 0;
	virtual string getAgentCreator() = 0;
	virtual void getAgentMove(RobotMoveRequest& rmr, GameBoard::SROW* srs, GameBoard::ROW* lrs) = 0;
	virtual void setRobotColor(Color) = 0;
	//Returns a deep copy of the robot agents
	virtual RobotAgent* clone() = 0;
	//for now, might change
	
protected:
	string agentName;
	string agentCreator;
	Color robotColor;
	AgentSquare shortRangeScan[GameBoard::SHORT_RANGE][GameBoard::SHORT_RANGE];
	AgentSquare longRangeScan[GameBoard::BOARD_SIZE + 2][GameBoard::BOARD_SIZE + 2];

};
