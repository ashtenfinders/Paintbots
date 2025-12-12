#pragma once
#include <string>
#include "GameBoard.h"
#include "RobotMoveRequest.h"
using namespace std;
class RobotAgent
{
	//Not sure yet whether these should all be private or public!!
	virtual string getAgentName() = 0;
	virtual string getAgentCreator() = 0;
	virtual void getAgentMove(RobotMoveRequest& rmr, GameBoard::SROW* srs, GameBoard::ROW* lrs) = 0;
	virtual void setRobotColor(Color) = 0;
	//Returns a deep copy of the robot agents
	virtual RobotAgent* clone() = 0;

	string agentName;
	string agentCreator;
};
