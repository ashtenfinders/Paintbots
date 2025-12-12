#include "TestAgents.h"

string LazyAgent::getAgentName()
{
	return agentName;
}

string LazyAgent::getAgentCreator()
{
	return agentCreator;
}

void LazyAgent::getAgentMove(RobotMoveRequest& rmr, GameBoard::SROW* srs, GameBoard::ROW* lrs)
{



}
//Note: The caller is now responsible for this!
RobotAgent* LazyAgent::clone()
{
	LazyAgent* newAgent = new LazyAgent();
	newAgent->agentCreator = agentCreator;
	newAgent->agentName = agentName;
	newAgent->robotColor = robotColor;
	for (int i = 0; i < GameBoard::SHORT_RANGE; i++)
	{
		for (int j = 0; j < GameBoard::SHORT_RANGE; j++)
		{
			newAgent->shortRangeScan[i][j] = shortRangeScan[i][j];
		}
	}

	for (int i = 0; i < GameBoard::BOARD_SIZE + 2;i++)
	{
		for (int j = 0; j < GameBoard::BOARD_SIZE + 2; j++)
		{
			newAgent->longRangeScan[i][j] = longRangeScan[i][j];
		}
	}
	return newAgent;
}


LazyAgent::LazyAgent()
{
	agentName = "LazyAgent";
	agentCreator = "";
}



void LazyAgent::setRobotColor(Color color)
{
	robotColor = color;
}

string RandomAgent::getAgentName()
{
	return agentName;
}

string RandomAgent::getAgentCreator()
{
	return agentCreator;
}

void RandomAgent::getAgentMove(RobotMoveRequest& rmr, GameBoard::SROW* srs, GameBoard::ROW* lrs)
{


}
RobotAgent* RandomAgent::clone()
{
	RandomAgent* newAgent = new RandomAgent();
	newAgent->agentCreator = agentCreator;
	newAgent->agentName = agentName;
	newAgent->robotColor = robotColor;
	for (int i = 0; i < GameBoard::SHORT_RANGE; i++)
	{
		for (int j = 0; j < GameBoard::SHORT_RANGE; j++)
		{
			newAgent->shortRangeScan[i][j] = shortRangeScan[i][j];
		}
	}

	for (int i = 0; i < GameBoard::BOARD_SIZE + 2;i++)
	{
		for (int j = 0; j < GameBoard::BOARD_SIZE + 2; j++)
		{
			newAgent->longRangeScan[i][j] = longRangeScan[i][j];
		}
	}

	return newAgent;
}
RandomAgent::RandomAgent()
{
	agentName = "RandomAgent";
	agentCreator = "";
}

void RandomAgent::setRobotColor(Color color)
{
	robotColor = color;
}

