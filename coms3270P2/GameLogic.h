#pragma once
#include<string>
#include "Config.h"
#include "GameBoard.h"
#include "TestAgents.h"
#include "RobotAgent.h"

using namespace std;
class GameLogic
{
public:
	
	static GameLogic& getInstance(string password);
	void resetGame();
	void resetGame(Config c);
	
	~GameLogic();

	void playGame(string redname, string bluename);

private:
	GameLogic(const GameLogic&) = delete;
	GameLogic& operator=(const GameLogic&) = delete;
	void moveFog(GameBoard&);
	GameLogic();
	int turn;
	RobotAgent* redRobot;
	RobotAgent* blueRobot;
	Config config;
	

};

