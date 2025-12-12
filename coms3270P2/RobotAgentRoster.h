#pragma once
#include "RobotAgent.h"
#include <vector>
class RobotAgentRoster
{

public:
	
	RobotAgentRoster();
	void add(RobotAgent*);
	//Returns a pointer to the ith agent starting at index 0
	RobotAgent* operator[](const int i);
	//Returns the robot agent pointer with the matching name
	RobotAgent* operator[](const string);


private:
	vector<RobotAgent> agentsList;
	//RobotAgent agentsList[];
	

};

