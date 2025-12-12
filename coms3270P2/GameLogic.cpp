#include "GameLogic.h"
#include "RobotAgentRoster.h"

void GameLogic::resetGame()
{
	delete redRobot;
	delete blueRobot;
	redRobot = nullptr;
	blueRobot = nullptr;

	GameBoard::getInstance("xyzzy").resetBoard();
	turn = 0;

}

void GameLogic::resetGame(Config c)
{
	delete redRobot;
	delete blueRobot;
	redRobot = nullptr;
	blueRobot = nullptr;

	GameBoard::getInstance("xyzzy").resetBoard(c);
	turn = 0;

}

GameLogic::GameLogic()
{
	turn = 0;
	redRobot = nullptr;
	blueRobot = nullptr;
	
}

GameLogic::~GameLogic()
{
	delete redRobot;
	delete blueRobot;
}


void GameLogic::playGame(string redname, string bluename)
{
	RobotAgentRoster roster = RobotAgentRoster();
	redRobot = roster[redname]->clone();
	blueRobot = roster[bluename]->clone();
	
	GameBoard& board = GameBoard::getInstance("xyzzy");

	//300 turn game
	while (turn < 300)
	{
		RobotMoveRequest redMove{};
		RobotMoveRequest blueMove{};

		GameBoard::SROW* redSRS = board.getShortRangeScan(Red);
		GameBoard::SROW* blueSRS = board.getShortRangeScan(Blue);
		GameBoard::ROW* redLRS = board.getLongRangeScan(Red);
		GameBoard::ROW* blueLRS = board.getLongRangeScan(Blue);

		


	}

	

}


GameLogic& GameLogic::getInstance(string password)
{
	//In c++ static calls the default contructor once initially but never calls 
	//it again, then it persists for the rest of the program!
	static GameLogic instance;
	if (password != "xyzzy")
	{
		throw invalid_argument("Invalid Password");
	}
	return instance;
}