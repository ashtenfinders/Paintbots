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

vector<int> GameBoard::chooseSquares(int amountOfSquares)
{
	const int n = BOARD_SIZE * BOARD_SIZE;
	vector<int> squares(n);
	for (int i = 0; i < n; i++)
	{
		squares[i] = i;
	}

	shuffle(squares.begin(), squares.end(), gen);

	vector<int> chosen(squares.begin(), squares.begin() + amountOfSquares);
	int size = chosen.size();
	return chosen;

}
vector<int> GameBoard::chooseSquares(int amountOfSquares, vector<int>& itemsToRemove)
{
	const int n = BOARD_SIZE * BOARD_SIZE;
	vector<int> squares;
	int count = 0;
	for (int i = 0; i < n; i++)
	{
		//If it is a square that is missing
		if (find(itemsToRemove.begin(), itemsToRemove.end(), count) != itemsToRemove.end())
		{
			count++;
			continue;
		}
		squares.push_back(i);
		count++;
	}

	shuffle(squares.begin(), squares.end(), gen);

	vector<int> chosen(squares.begin(), squares.begin() + amountOfSquares);
	int size = chosen.size();
	return chosen;
}



void GameBoard::resetBoard()
{
	config = Config();
	int fogSquares = getRandomNumber(config.getFogLowerBound(), config.getFogUpperBound());
	int rockSquares = getRandomNumber(config.getRockLowerBound(), config.getRockUpperBound());

	vector<int> fogRandomSquares = chooseSquares(fogSquares);
	vector<int> rockRandomSquares = chooseSquares(rockSquares);
	vector<int> knownFilledSquares;
	
	
	
	//Randomly add rocks and fog to the board
	int count = 0;
	for (int i = 1; i < BOARD_SIZE + 1; i++)
	{
		for (int j = 1; j < BOARD_SIZE + 1; j++)
		{
			bool filled = false;

			if (find(fogRandomSquares.begin(), fogRandomSquares.end(), count) != fogRandomSquares.end())
			{
				board[i][j].Fog = &Square::FogInstance;
				filled = true;

			}
			if (find(rockRandomSquares.begin(), rockRandomSquares.end(), count) != rockRandomSquares.end())
			{
				board[i][j].Rock = &Square::RockInstance;
				filled = true;
			}
			if (filled)
			{
				knownFilledSquares.push_back(count);
			}
		}
	}
	
	vector<int> playerPositions = chooseSquares(2, knownFilledSquares);
	count = 0;
	for (int i = 1; i < BOARD_SIZE + 1; i++)
	{
		for (int j = 1; j < BOARD_SIZE + 1; j++)
		{
			if (find(playerPositions.begin(), playerPositions.end(), count) != playerPositions.end())
			{
				//Come back to this!!!!
				//board[i][j].setRobot();
			}
		}
	}

	
}
GameBoard::GameBoard()
{
	////Set the wall border and initialize the board
	bool borderRow = false;
	bool borderCol = false;
	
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

}

void GameBoard::resetBoard(Config c)
{
	//Default operator =
	config = c;
	



}

Square& GameBoard::getSquareContent(const Location& location)
{
	if (location.row < 0 || location.row >= BOARD_SIZE + 2 ||
		location.col < 0 || location.col >= BOARD_SIZE + 2)
	{
		throw runtime_error("Index out of bounds");
	}
	
	return board[location.row][location.col];

}

bool GameBoard::moveRobot(RobotMoveRequest moveRequest)
{

}





