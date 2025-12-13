#pragma once
#include "RobotAgent.h"
#include <random>
//The laz yrobot agent does not move from the initial square and fires a paint blob each turn in a
//random direction
class LazyAgent : public RobotAgent
{
public:
	string getAgentName();
	string getAgentCreator();
	void getAgentMove(RobotMoveRequest& rmr, GameBoard::SROW* srs, GameBoard::ROW* lrs);
	void setRobotColor(Color);
	RobotAgent* clone();
	LazyAgent();
private:


};
//The random robot agent moves in a random direction to a legal square
//(non rock or wall or other robot) and never fires
class RandomAgent : public RobotAgent
{
public:
	string getAgentName();
	string getAgentCreator();
	void getAgentMove(RobotMoveRequest& rmr, GameBoard::SROW* srs, GameBoard::ROW* lrs);
	void setRobotColor(Color);
	RobotAgent* clone();
	RandomAgent();
private:
	Direction dir;
	

};
class TrailFollower : public RobotAgent {
public:
    TrailFollower();

    virtual string getAgentName();
    virtual string getAgentCreator();
    virtual void getAgentMove(RobotMoveRequest& rmr, GameBoard::SROW* srs, GameBoard::ROW* lrs);
    virtual RobotAgent* clone();
    virtual void setRobotColor(Color color);

private:
    Direction dir;  // Robot's current direction

    // Helper functions
    void followTrail(RobotMoveRequest& rmr, GameBoard::SROW* srs);
    void longRangeStrategy(RobotMoveRequest& rmr, GameBoard::ROW* lrs);
    bool isObstacle(const AgentSquare& sq);
};

