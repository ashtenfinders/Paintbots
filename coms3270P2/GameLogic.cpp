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
	RobotMoveRequest bluePrevious{};
	RobotMoveRequest redPrevious{};

	RobotAgentRoster roster = RobotAgentRoster();
	redRobot = roster[redname]->clone();
	blueRobot = roster[bluename]->clone();
	if (redRobot == nullptr || blueRobot == nullptr)
	{
		throw runtime_error("Improper type names!");
	}
	redRobot->setRobotColor(Red);
	blueRobot->setRobotColor(Blue);
	
	GameBoard& board = GameBoard::getInstance("xyzzy");

	//300 turn game
	while (turn < 300)
	{
		//enums to 0 and bools to false
		RobotMoveRequest redMove{};
		RobotMoveRequest blueMove{};

		GameBoard::SROW* redSRS = board.getShortRangeScan(Red);
		GameBoard::SROW* blueSRS = board.getShortRangeScan(Blue);
		GameBoard::ROW* redLRS = board.getLongRangeScan(Red);
		GameBoard::ROW* blueLRS = board.getLongRangeScan(Blue);

		if (redPrevious.longRangeScan && redLongRangesUsed < config.getLongRangeLimit())
		{
			//Reminder, have the agents check for nullptrs
			redRobot->getAgentMove(redMove, redSRS, redLRS);
			redLongRangesUsed++;
		}
		else
		{
			redRobot->getAgentMove(redMove, redSRS, nullptr);
		}
		
		if (bluePrevious.longRangeScan && blueLongRangesUsed < config.getLongRangeLimit())
		{
			blueRobot->getAgentMove(blueMove, blueSRS, blueLRS);
			blueLongRangesUsed++;

		}
		else
		{
			blueRobot->getAgentMove(blueMove, blueSRS, nullptr);
		}
		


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

		if (redMove.fire && redPaintBlobsUsed < config.getPaintBlobLimit())
		{
			board.paintBlobHit(Red, redMove);
			redPaintBlobsUsed++;
		}
		if (blueMove.fire && bluePaintBlobsUsed < config.getPaintBlobLimit())
		{
			board.paintBlobHit(Blue, blueMove);
			redPaintBlobsUsed++;
		}

		//Move the fog
		moveFog(board);
		//Update the previous for long range scan checking
		bluePrevious = blueMove;
		redPrevious = redMove;
		board.inncrementTurn();
		board.testPrintBoard();
		turn++;
	}

	//Winner!
	int redScore = board.redScore();
	int blueScore = board.blueScore();
	cout << "Red score: " << redScore << "\n";
	cout << "Blue score: " << blueScore << "\n";

	if (redScore > blueScore) {
		cout << "Red Wins!" << endl;
	}
	else if (blueScore > redScore)
	{
		cout << "Blue Wins!" << endl;
	}
	else
	{
		cout << "Tied!" << endl;
	}

}


void GameLogic::moveFog(GameBoard& board)
{
	
	vector<Location> fogPositions;
	static random_device rd;
	static mt19937 gen(rd());
	uniform_int_distribution<int> dist(0, 4);
	int choice = dist(gen);
	

	//Move the fog, fog is only on the playable square non walls
	for (int i = 1; i < GameBoard::BOARD_SIZE + 1; i++)
	{
		for (int j = 1; j < GameBoard::BOARD_SIZE + 1; j++)
		{
			if (board.getSquareContent(Location(i, j)).Fog->isPresent())
			{
				fogPositions.push_back(Location(i, j));
				
			}
		}
	}
	for (int i = 0; i < fogPositions.size(); i++)
	{
		Direction dir;
		if (choice == 0)
		{
			dir = Direction::North;
		}
		else if (choice == 1)
		{
			dir = Direction::South;
		}
		else if (choice == 2)
		{
			dir = Direction::East;
		}
		else if (choice == 3)
		{
			dir = Direction::West;
		}
		else
		{
			dir = Direction(0, 0);
		}
		int newRow = dir.dRow + fogPositions[i].row;
		int newCol = dir.dCol + fogPositions[i].col;

		//If there is already fog at the new position (no movement or just a square with fog already, we won't move)
		if (!(board.getSquareContent(Location(newRow, newCol)).Fog->isPresent()))
		{
			//Don't move it
			continue;
		}
		//Swap fogs.
		board.getSquareContent(Location(newRow, newCol)).Fog = &Square::FogInstance;
		board.getSquareContent(fogPositions[i]).Fog = &Square::NotPresentInstance;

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