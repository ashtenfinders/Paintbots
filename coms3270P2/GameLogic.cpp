#include "GameLogic.h"
#include "RobotAgentRoster.h"
#include "TestAgents.h"
#include "RobotAgent.h"

void GameLogic::resetGame()
{
	delete redRobot;
	delete blueRobot;
	redRobot = nullptr;
	blueRobot = nullptr;
	config = Config();
	GameBoard::getInstance("xyzzy").resetBoard();
	turn = 0;
	

}

void GameLogic::resetGame(Config c)
{
	delete redRobot;
	delete blueRobot;
	redRobot = nullptr;
	blueRobot = nullptr;
	config = c;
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
	int bluePaintBlobsUsed =0;
	int redPaintBlobsUsed =0;
	int blueLongRangesUsed =0;
	int redLongRangesUsed= 0;

	RobotAgentRoster roster = RobotAgentRoster();
	redRobot = roster[redname]->clone();
	redRobot->setRobotColor(Red);
	blueRobot = roster[bluename]->clone();
	blueRobot->setRobotColor(Blue);
	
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

		redRobot->getAgentMove(redMove, redSRS, redLRS);
		blueRobot->getAgentMove(blueMove, blueSRS ,blueLRS);


		bool redMoved = board.moveRobot(Red, redMove);
		bool blueMoved = board.moveRobot(Blue, blueMove);

		//If these are false then a rock or a wall was hit by a robot and game ends
		if (!redMoved || !blueMoved)
		{
			//End game
			cout << "Game ended due to invalid move.\n";
			break;
		}
		//Both robots in same square
		if (board.getRobotLocation(Red) == board.getRobotLocation(Blue))
		{
			//End game
			cout << "Game ended due to invalid move.\n";
			break;
		}









		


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