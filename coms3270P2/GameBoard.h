#pragma once
#include <string>
#include "Square.h"
#include "Config.h"
#include "RobotMoveRequest.h"
#include <random>
#include <algorithm>
#include <vector>
#include <unordered_map>

class GameBoard
{

	//I can add private members and methods to this class
public:
	
	const static int BOARD_SIZE = 15;
	
	//Full row
	typedef AgentSquare ROW[BOARD_SIZE + 2];
	//Short row
	typedef AgentSquare SROW[3];

	static GameBoard& getInstance(string);

	//Resets to a default configuration
	void resetBoard();

	//Resets to configuration specified by config object
	void resetBoard(Config);
	//
	Square& getSquareContent(const Location&);

	bool moveRobot(RobotMoveRequest);

	bool paintBlobHit(RobotMoveRequest);

	void setSquareColor(const Location&, Color);

	const RobotContent& getRobotContent(Color);

	int blueScore() const;
	int redScore() const;
	int turnNumber() const;

	ROW* getLongRangeScan(Color) const;

	SROW* getShortRangeScan(Color) const;

	void testPrintBoard();
	void testPrintSquare(Location);

private:
	//This removes the ability to create a copy of this class
	GameBoard(const GameBoard&) = delete;
	GameBoard& operator=(const GameBoard&) = delete;
	//Generating a seed
	GameBoard() : gen(random_device{}()) {}

	InternalSquare board[BOARD_SIZE + 2][BOARD_SIZE + 2];
	Config config;
	mt19937 gen;
	Location redRobotLocation;
	Location blueRobotLocation;
	int getRandomNumber(int, int);
	vector<int> chooseSquares(int);
	vector<int> chooseSquares(int, vector<int>&);

	
	



};

