#pragma once
#include "Util.h"
#include "Content.h"
#include <stdexcept>


using namespace std;
class Square
{
public:
	//These are singletons for the immutable Content types, the unchanging ones, placeholder ones
	//that don't need to ever have multiple instances
	static NotPresent NotPresentInstance;
	static RockContent RockInstance;
	static FogContent FogInstance;
	static WallContent WallInstance;

	//Pointers to Content types, the behaviors for "strategy" pattern
	Content* Rock = &NotPresentInstance;
	Content* Fog = &NotPresentInstance;
	Content* SquareColor = &NotPresentInstance;
	Content* Robot = &NotPresentInstance;
	Content* Wall = &NotPresentInstance;

	Square();

};

//Obscured squares have no information about them and are used with external robot agents when 
//a square is not seeable due to fog.
class ObscuredSquare : public Square
{
public:
	ObscuredSquare();
};

//Internal square is used in game execution. Additional member variables and methods can be added to this class to support game execution
class InternalSquare : public Square
{
private:
	SquareColorContent internalSquareColor = SquareColorContent(None);
	//Default direction is east!
	RobotContent RobotInstance = RobotContent(None, Direction{ 0,1 }, None);


public:
	InternalSquare();
	//Note: Robot color, Direction, Paint color
	void setRobot(Color, Direction, Color);
	void setSquareColor(Color);

};

//Agent squares contain only information that is allowed for use by agents to determine their next move
class AgentSquare : public Square
{
private:
	SquareColorContent agentSquareColor = SquareColorContent(None);
public:
	//AgentSquare(Color, bool, bool, bool, Color);
	//AgentSquare(InternalSquare); 
	//Converting an internal square to an agentsquare
	AgentSquare();
	void convert(InternalSquare&);

};



