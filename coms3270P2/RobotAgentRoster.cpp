#include "RobotAgentRoster.h"
#include "BeatRandom.h"


RobotAgentRoster::RobotAgentRoster()
{
	agentsList.push_back(new LazyAgent());
	agentsList.push_back(new RandomAgent());
	agentsList.push_back(new BeatRandom());
	agentsList.push_back(new TrailFollower());
}

//Note the caller owns the agent object! Just recieving a pointer!
void RobotAgentRoster::add(RobotAgent* agent)
{
	agentsList.push_back(agent);
}

RobotAgent* RobotAgentRoster::operator[](const int i)
{
	//Out of bounds!
	if (i < 0 || i >= agentsList.size())
	{
		return nullptr;
	}
	return agentsList[i];
}
//If multiple agents have the same name, only the first is returned
RobotAgent* RobotAgentRoster::operator[](const string name)
{
	for (int i = 0; i < agentsList.size(); i++)
	{

		if (agentsList[i]->getAgentName() == name)
		{
			return agentsList[i];
		}

	}
	return nullptr;
}



RobotAgentRoster::~RobotAgentRoster() {
	for (int i = 0; i < agentsList.size();i++) {
		delete agentsList[i];
	}
}

