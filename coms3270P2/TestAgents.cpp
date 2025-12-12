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
RobotAgent* LazyAgent::clone()
{
	return nullptr;
}


LazyAgent::LazyAgent()
{
}

void LazyAgent::setRobotColor(Color color)
{
	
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
	return nullptr;
}
RandomAgent::RandomAgent()
{
	

}
void RandomAgent::setRobotColor(Color color)
{

}

