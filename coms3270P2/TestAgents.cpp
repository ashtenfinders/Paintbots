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
		dir.RotateLeft();
	}
	//Turn right
	else if (randomChoice == 0)
	{
		rmr.move = TurnRight;
		dir.RotateRight();
	}
	//Move forward chosen
	else
	{

		Location location = Location(1, 1);
		if (srs[location.row][location.col].Fog->isPresent())
		{
			rmr.move = NoMove;
			return;
		}

		if (dir.dRow == Direction::North.dRow && dir.dCol == Direction::North.dCol)
		{
			// Handle North direction
			location.col += Direction::North.dCol;
			location.row += Direction::North.dRow;
			
		}
		else if (dir.dRow == Direction::East.dRow && dir.dCol == Direction::East.dCol)
		{
			// Handle East direction
			location.col += Direction::East.dCol;
			location.row += Direction::East.dRow;

		}
		else if (dir.dRow == Direction::South.dRow && dir.dCol == Direction::South.dCol)
		{
			// Handle South direction
			location.col += Direction::South.dCol;
			location.row += Direction::South.dRow;

		}
		else if (dir.dRow == Direction::West.dRow && dir.dCol == Direction::West.dCol)
		{
			// Handle West direction
			location.col += Direction::West.dCol;
			location.row += Direction::West.dRow;
			
		}
		else
		{
			throw runtime_error("Improper direction!");
		}
		if (srs[location.row][location.col].Wall->isPresent() ||
			srs[location.row][location.col].Robot->isPresent() ||
			srs[location.row][location.col].Rock->isPresent())
		{
			rmr.move = NoMove;
		}
		else
		{
			rmr.move = MoveForward;
		}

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

