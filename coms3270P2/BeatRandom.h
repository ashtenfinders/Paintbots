#pragma once

#include "RobotAgent.h"
#include "GameBoard.h"
#include "RobotMoveRequest.h"

class BeatRandom: public RobotAgent
{
public:
    BeatRandom();

    // Required methods
    virtual string getAgentName() override;
    virtual string getAgentCreator() override;
    virtual void getAgentMove(RobotMoveRequest& rmr, GameBoard::SROW* srs, GameBoard::ROW* lrs) override;
    virtual RobotAgent* clone() override;
    virtual void setRobotColor(Color color) override;

private:
    Direction dir;


};

