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

	// Robot is always at center of short-range scan
	int robotRow = 1;
	int robotCol = 1;

	rmr.fire = false;
	rmr.longRangeScan = false;

	int randomChoice = dist(gen);

	
	if (srs[robotRow][robotCol].Fog->isPresent())
	{
		rmr.move = NoMove;
		return;
	}

	
	if (randomChoice == 1)
	{
		rmr.move = TurnLeft;
		dir.RotateLeft();
		return;
	}
	
	else if (randomChoice == 0)
	{
		rmr.move = TurnRight;
		dir.RotateRight();
		return;
	}
	// Move forward
	int forwardRow = robotRow + dir.dRow;
	int forwardCol = robotCol + dir.dCol;

	// Check bounds first
	if (forwardRow < 0 || forwardRow >= 3 || forwardCol < 0 || forwardCol >= 3)
	{
		rmr.move = NoMove;
		return;
	}

	AgentSquare& forwardSquare = srs[forwardRow][forwardCol];

	// Ensure all content pointers are valid
	if (!forwardSquare.Wall || !forwardSquare.Rock || !forwardSquare.Robot || !forwardSquare.Fog)
	{
		rmr.move = NoMove;
		return;
	}

	// Now check for obstacles or fog
	if (forwardSquare.Wall->isPresent() ||
		forwardSquare.Rock->isPresent() ||
		forwardSquare.Robot->isPresent() ||
		forwardSquare.Fog->isPresent())
	{
		rmr.move = NoMove;
	}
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
	//Robots always start pointing east
	Direction::East;
}

void RandomAgent::setRobotColor(Color color)
{
	robotColor = color;
}




