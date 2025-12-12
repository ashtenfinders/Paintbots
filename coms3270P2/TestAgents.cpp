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
	//Lazy agent doesn't use srs or lrs!
	rmr.fire = true;
	rmr.longRangeScan = false;
	static random_device rd;
	static mt19937 gen(rd());
	//Inclusive
	uniform_int_distribution<int> dist(0, 2);

	int randomChoice = dist(gen);

	if (randomChoice == 1)
	{
		rmr.move = TurnLeft;
	}
	else if (randomChoice == 0)
	{
		rmr.move = TurnRight;
	}
	else
	{
		rmr.move = NoMove;
	}
}
//Note: The caller is now responsible for this!
RobotAgent* LazyAgent::clone()
{
	LazyAgent* newAgent = new LazyAgent();
	newAgent->agentCreator = agentCreator;
	newAgent->agentName = agentName;
	newAgent->robotColor = robotColor;
	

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
	static random_device rd;
	static mt19937 gen(rd());
	uniform_int_distribution<int> dist(0, 2);
	AgentSquare robotSquare = srs[1][1];
	int randomChoice = dist(gen);

	rmr.fire = false;
	rmr.longRangeScan = false;

	//Turn left
	if (randomChoice == 1)
	{
		rmr.move = TurnLeft;
	}
	//Turn right
	else if (randomChoice == 0)
	{
		rmr.move = TurnRight;
	}
	//Move forward
	else
	{
		
		
		rmr.move = MoveForward;
	}






}
RobotAgent* RandomAgent::clone()
{
	RandomAgent* newAgent = new RandomAgent();
	newAgent->agentCreator = agentCreator;
	newAgent->agentName = agentName;
	newAgent->robotColor = robotColor;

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

