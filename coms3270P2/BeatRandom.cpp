#include "BeatRandom.h"
#include <random>


using namespace std;

BeatRandom::BeatRandom() {
    agentName = "BeatRandom";
    agentCreator = "AntiRandom";
    dir = Direction::East;  
}

string BeatRandom::getAgentName() {
    return agentName;
}

string BeatRandom::getAgentCreator() {
    return agentCreator;
}

void BeatRandom::setRobotColor(Color color) {
    robotColor = color;
}

// Main logic
void BeatRandom::getAgentMove(RobotMoveRequest& rmr, GameBoard::SROW* srs, GameBoard::ROW* lrs) {
    
    rmr.fire = false;
    rmr.longRangeScan = false;

    
    int robotRow = 1;
    int robotCol = 1;

    
    if (srs[robotRow][robotCol].Fog->isPresent()) {
        rmr.move = NoMove;
        return;
    }

    
    int forwardRow = robotRow + dir.dRow;
    int forwardCol = robotCol + dir.dCol;

  
    if (forwardRow < 0 || forwardRow >= 3 || forwardCol < 0 || forwardCol >= 3) {
        rmr.move = TurnRight;
        dir.RotateRight();
        return;
    }

    AgentSquare& forwardSquare = srs[forwardRow][forwardCol];

    if (forwardSquare.Wall->isPresent() ||
        forwardSquare.Rock->isPresent() ||
        forwardSquare.Robot->isPresent() ||
        forwardSquare.Fog->isPresent())
    {
        //Right turn when blocked
        rmr.move = TurnRight;
        dir.RotateRight();
    }
    else {
        
        rmr.move = MoveForward;
    }
}

RobotAgent* BeatRandom::clone() {
    BeatRandom* newAgent = new BeatRandom();
    newAgent->agentCreator = agentCreator;
    newAgent->agentName = agentName;
    newAgent->robotColor = robotColor;
    newAgent->dir = dir;

    for (int i = 0; i < GameBoard::BOARD_SIZE + 2; i++) {
        for (int j = 0; j < GameBoard::BOARD_SIZE + 2; j++) {
            newAgent->longRangeScan[i][j] = longRangeScan[i][j];
        }
    }
    return newAgent;
}