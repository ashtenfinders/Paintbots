#include "GameBoard.h"
#include <stdexcept>



GameBoard& GameBoard::getInstance(string password)
{
	//In c++ static calls the default contructor once initially but never calls 
	//it again, then it persists for the rest of the program!
	static GameBoard instance;
	if (password != "xyzzy")
	{
		throw invalid_argument("Invalid Password");
	}
	return instance;
}

int GameBoard::getRandomNumber(int left, int right)
{
	uniform_int_distribution<> dis(left, right);
	return dis(gen);
}



void GameBoard::resetBoard()
{
	config = Config();
	bool borderRow = false;
	bool borderCol = false;
	int fogSquares = getRandomNumber(config.getFogLowerBound(), config.getFogUpperBound());
	int rockSquares = getRandomNumber(config.getRockLowerBound(), config.getRockUpperBound());


	//Reset the board and add the wall border
	for (int i = 0; i < BOARD_SIZE + 2; i++)
	{
		if (i == 0 || i == (BOARD_SIZE + 2) - 1)
		{
			borderRow = true;
		}
		else
		{
			borderRow = false;
		}
		for (int j = 0; j < BOARD_SIZE + 2; j++)
		{
			if (j == 0 || j == (BOARD_SIZE + 2) - 1)
			{
				borderCol = true;
			}
			else
			{
				borderRow = false;
			}

			board[i][j] = InternalSquare();
			if (borderRow == true || borderCol == true)
			{
				board[i][j].Wall = &Square::WallInstance;
			}
		}
	}
	
	
	
	for (int i = 1; i < BOARD_SIZE + 1; i++)
	{
		for (int j = 1; j < BOARD_SIZE + 1; j++)
		{
			
		}
	}
	int x;

	

	
}

void GameBoard::resetBoard(Config c)
{
	//Default operator =
	config = c;
	



}

//Square& getSquareContent(const Location& location)
//{
	
//}





