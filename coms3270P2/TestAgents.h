#pragma once
#include "RobotAgent.h"
//The laz yrobot agent does not move from the initial square and fires a paint blob each turn in a
//random direction
class LazyAgent : public RobotAgent
{




};
//The random robot agent moves in a random direction to a legal square
//(non rock or wall or other robot) and never fires
class RandomAgent : public RobotAgent
{

};

