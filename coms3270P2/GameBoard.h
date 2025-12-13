#pragma once
#include <string>
#include "Square.h"
#include "Config.h"
#include "RobotMoveRequest.h"
#include <random>
#include <algorithm>
#include <vector>
#include <iostream>


class GameBoard
{

	//I can add private members and methods to this class
public:
	
	const static int BOARD_SIZE = 15;
	const static int SHORT_RANGE = 3;
	
	//Full row
	typedef AgentSquare ROW[BOARD_SIZE + 2];
	//Short row
	typedef AgentSquare SROW[SHORT_RANGE];

	static GameBoard& getInstance(string);

	//Resets to a default configuration
	void resetBoard();

	//Resets to configuration specified by config object
	void resetBoard(Config);
	//
	Square& getSquareContent(const Location&);

	bool moveRobot(Color, RobotMoveRequest);

	bool paintBlobHit(Color, RobotMoveRequest);

	void setSquareColor(const Location&, Color);

	const RobotContent& getRobotContent(Color);
	const Location& getRobotLocation(Color robotColor) const;
	int blueScore() const;
	int redScore() const;
	int turnNumber() const;

	ROW* getLongRangeScan(Color);

	SROW* getShortRangeScan(Color);

	void testPrintBoard();
	void testPrintSquare(Location);

	void inncrementTurn();

private:
	//This removes the ability to create a copy of this class
	GameBoard(const GameBoard&) = delete;
	GameBoard& operator=(const GameBoard&) = delete;
	//Generating a seed
	GameBoard();

	InternalSquare board[BOARD_SIZE + 2][BOARD_SIZE + 2];
	Config config;
	mt19937 gen;
	Location redRobotLocation;
	Location blueRobotLocation;

	//SROW shortRangeBlue[3];
	//SROW shortRangeRed[3];
	AgentSquare shortRangeBlue[SHORT_RANGE][SHORT_RANGE];
	AgentSquare shortRangeRed[SHORT_RANGE][SHORT_RANGE];

	AgentSquare longRangeScan[BOARD_SIZE + 2][BOARD_SIZE + 2];
	int turnNumberValue;
	int getRandomNumber(int, int);
	vector<int> chooseSquares(int);
	vector<int> chooseSquares(int, vector<int>&);

	
	



};

