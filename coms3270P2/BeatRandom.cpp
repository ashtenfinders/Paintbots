#include "BeatRandom.h"
#include <random>


using namespace std;

BeatRandom::BeatRandom() {
    agentName = "BeatRandom";
    agentCreator = "AntiRandom";
    dir = Direction::East;  // Default starting direction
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
    // Always fire if opponent is in front
    rmr.fire = false;
    rmr.longRangeScan = false;

    // Robot is always at center of short-range scan
    int robotRow = 1;
    int robotCol = 1;

    // If in fog, do nothing
    if (srs[robotRow][robotCol].Fog->isPresent()) {
        rmr.move = NoMove;
        return;
    }

    // Try to paint forward if safe
    int forwardRow = robotRow + dir.dRow;
    int forwardCol = robotCol + dir.dCol;

    // Check bounds
    if (forwardRow < 0 || forwardRow >= 3 || forwardCol < 0 || forwardCol >= 3) {
        rmr.move = TurnRight;
        dir.RotateRight();
        return;
    }

    AgentSquare& forwardSquare = srs[forwardRow][forwardCol];

    // Avoid walls, rocks, robots, fog
    if (forwardSquare.Wall->isPresent() ||
        forwardSquare.Rock->isPresent() ||
        forwardSquare.Robot->isPresent() ||
        forwardSquare.Fog->isPresent())
    {
        // Simple strategy: turn right if blocked
        rmr.move = TurnRight;
        dir.RotateRight();
    }
    else {
        // Move forward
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