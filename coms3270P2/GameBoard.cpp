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


const Location& GameBoard::getRobotLocation(Color robotColor) const {
	if (robotColor == Red) return redRobotLocation;
	else if (robotColor == Blue) return blueRobotLocation;
	else throw std::runtime_error("Invalid robot color");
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
			board[i][j].setSquareColor(White);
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
			count++;
		}
	}
	Color colors[2]{Red, Blue};
	vector<int> playerPositions = chooseSquares(2, knownFilledSquares);
	count = 0;
	int colorCount = 0;
	for (int i = 1; i < BOARD_SIZE + 1; i++)
	{
		for (int j = 1; j < BOARD_SIZE + 1; j++)
		{
			if (find(playerPositions.begin(), playerPositions.end(), count) != playerPositions.end())
			{
				//Come back to this!!!!
				board[i][j].setRobot(colors[colorCount], Direction{0, 1}, colors[colorCount]);
				if (colors[colorCount] == Red)
				{
					redRobotLocation = { i,j };
				}
				else
				{
					blueRobotLocation = { i, j };
				}
				colorCount++;
			}
			count++;
		}
	}

	
}
GameBoard::GameBoard() : gen(random_device{}())
{
	////Set the wall border and initialize the board
	bool borderRow = false;
	bool borderCol = false;
	turnNumberValue = 0;
	
	
	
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
				borderCol = false;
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
	config = c;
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
			board[i][j].setSquareColor(White);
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
			count++;
		}
	}
	Color colors[2]{ Red, Blue };
	vector<int> playerPositions = chooseSquares(2, knownFilledSquares);
	count = 0;
	int colorCount = 0;
	for (int i = 1; i < BOARD_SIZE + 1; i++)
	{
		for (int j = 1; j < BOARD_SIZE + 1; j++)
		{
			if (find(playerPositions.begin(), playerPositions.end(), count) != playerPositions.end())
			{
				//Come back to this!!!!
				board[i][j].setRobot(colors[colorCount], Direction{ 0, 1 }, colors[colorCount]);
				if (colors[colorCount] == Red)
				{
					redRobotLocation = { i,j };
				}
				else
				{
					blueRobotLocation = { i, j };
				}
				colorCount++;
			}
			count++;
		}
	}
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

//If able to make the move return true!
bool GameBoard::moveRobot(Color robotColor, RobotMoveRequest moveRequest)
{
	Location& robotLocation =
		(robotColor == Red) ? redRobotLocation :
		(robotColor == Blue) ? blueRobotLocation :
		throw runtime_error("Invalid robot color");
	InternalSquare& currentSquare = board[robotLocation.row][robotLocation.col];
	//Make sure there is a robot on this square
	if (!(currentSquare.Robot->isPresent()))
	{
		//Shouldn't happen!
		//throw runtime_error("Not at location!");
		return false;
	}
	RobotContent* rc = dynamic_cast<RobotContent*>(currentSquare.Robot);
	if (rc == nullptr)
	{
		//throw runtime_error("Downcast failure");
		return false;
	}
	
	//On a move robot request you are always going to move!
	if (moveRequest.move == TurnLeft)
	{
		rc->setRobotDir(rc->getDirection().RotateLeft());
		

	}
	else if (moveRequest.move == TurnRight)
	{
		rc->setRobotDir(rc->getDirection().RotateRight());
	}
	else if (moveRequest.move == MoveForward)
	{
		//Move forward in the proper direction!
		int newRow = robotLocation.row + rc->getDirection().dRow;
		int newCol = robotLocation.col + rc->getDirection().dCol;

		//Check out of bounds, this should never happen though
		if (newRow < 0 || newRow >= BOARD_SIZE + 2 || newCol < 0 || newCol >= BOARD_SIZE + 2)
		{

			return false;
		}

		InternalSquare& newSquare = board[newRow][newCol];

		//Cannot move to this square
		if (newSquare.Rock->isPresent() ||
			newSquare.Wall->isPresent())
			//newSquare.Robot->isPresent())
		{
			return false;
		}

		currentSquare.Robot = &Square::NotPresentInstance;
		//Change it's color
		currentSquare.setSquareColor(rc->getPaintColor());

		
		newSquare.setRobot(rc->getColor(), rc->getDirection(), rc->getPaintColor());

		//Set the new location!
		robotLocation.row = newRow;
		robotLocation.col = newCol;
		return true;

	}

	return true;

}

//Checks for a hit and change opponents color it paints
bool GameBoard::paintBlobHit(Color robotColor, RobotMoveRequest moveRequest)
{
	if (!moveRequest.fire)
	{
		return false;
	}

	Location& firingLoc = (robotColor == Red) ? redRobotLocation : blueRobotLocation;
	Location& targetLoc = (robotColor == Red) ? blueRobotLocation : redRobotLocation;

	InternalSquare& firingSquare = board[firingLoc.row][firingLoc.col];
	RobotContent* rc = dynamic_cast<RobotContent*>(firingSquare.Robot);

	int row = firingLoc.row + rc->getDirection().dRow;
	int col = firingLoc.col + rc->getDirection().dCol;

	while (row >= 0 && row < BOARD_SIZE + 2 && col >= 0 && col < BOARD_SIZE + 2)
	{

		InternalSquare& square = board[row][col];
		if (square.Rock->isPresent() || square.Wall->isPresent())
		{
			return false;
		}

		if (row == targetLoc.row && col == targetLoc.col)
		{
			RobotContent* targetRC = dynamic_cast<RobotContent*>(square.Robot);
			if (!targetRC) throw runtime_error("Downcast failure on target robot");

			targetRC->setRobotPaintColor(rc->getColor());
			return true;
		}


		// Move forward in direction
		row += rc->getDirection().dRow;
		col += rc->getDirection().dCol;
	}
	return false;
	
}

void GameBoard::setSquareColor(const Location& location, Color color)
{
	if (location.row < 0 || location.row >= BOARD_SIZE + 2 ||
		location.col < 0 || location.col >= BOARD_SIZE + 2)
	{
		throw runtime_error("Index out of bounds");
	}
	InternalSquare& square = board[location.row][location.col];
	square.setSquareColor(color);

	
	
}

const RobotContent& GameBoard::getRobotContent(Color robotColor)
{
	Location robotLocation = blueRobotLocation;
	if (robotColor == Red)
	{
		robotLocation = redRobotLocation;
	}
	else if (robotColor == Blue)
	{
		robotLocation = blueRobotLocation;
	}
	else
	{
		throw runtime_error("No robot with that color.");
	}

	Square& square = getSquareContent(robotLocation);
	if (!square.Robot->isPresent())
	{
		// Shouldn't happen!
		throw runtime_error("Not at location!");
	}
	RobotContent* rc = dynamic_cast<RobotContent*>(square.Robot);
	if (rc == nullptr)
	{
		throw runtime_error("Downcast failure");
	}

	return *rc;

}
int GameBoard::blueScore() const
{
	int blueScore = 0;
	//Loop through the playable squares
	for (int i = 1; i < BOARD_SIZE + 1; i++)
	{

		for (int j = 1; j < BOARD_SIZE + 1; j++)
		{
			if (board[i][j].SquareColor->isPresent())
			{
				SquareColorContent* colorContent = dynamic_cast<SquareColorContent*>(board[i][j].SquareColor);
				if (colorContent == nullptr)
				{
					throw runtime_error("Downcast failure");
				}
				if (colorContent->getColor() == Blue)
				{
					blueScore++;
				}
			}
			
		}
	}
	return blueScore;

}

int GameBoard::redScore() const
{
	int redScore = 0;
	//Loop through the playable squares
	for (int i = 1; i < BOARD_SIZE + 1; i++)
	{

		for (int j = 1; j < BOARD_SIZE + 1; j++)
		{
			if (board[i][j].SquareColor->isPresent())
			{
				SquareColorContent* colorContent = dynamic_cast<SquareColorContent*>(board[i][j].SquareColor);
				if (colorContent == nullptr)
				{
					throw runtime_error("Downcast failure");
				}
				if (colorContent->getColor() == Red)
				{
					redScore++;
				}
			}

		}
	}
	return redScore;
}
//Note need to remember to keep track of this currently am not!
int GameBoard::turnNumber() const
{
	return turnNumberValue;

}


//Can see fog squares and what is in them
//A different object in part c will handle if the requesting robot is in fog??
GameBoard::ROW* GameBoard::getLongRangeScan(Color color) 
{
	
	Location robotLocation = blueRobotLocation;
	if (color == Red)
	{
		robotLocation = redRobotLocation;
	}
	else if (color == Blue)
	{
		robotLocation = blueRobotLocation;
	}
	else
	{
		throw runtime_error("No robot with that color.");
	}


	for (int i = 0; i < BOARD_SIZE + 2; i++)
	{
		for (int j = 0; j < BOARD_SIZE + 2; j++)
		{
			longRangeScan[i][j] = AgentSquare();
			longRangeScan[i][j].convert(board[i][j]);
		}
	}
	return longRangeScan;
	
}
//3x3
GameBoard::SROW* GameBoard::getShortRangeScan(Color color) 
{
	bool robotInFog = false;
	Location robotLocation = blueRobotLocation;
	SROW* matrix = shortRangeBlue;
	if (color == Red)
	{
		robotLocation = redRobotLocation;
		matrix = shortRangeRed;
	}
	else if (color == Blue)
	{
		robotLocation = blueRobotLocation;
		matrix = shortRangeBlue;
	}
	else
	{
		throw runtime_error("No robot with that color.");
	}
	InternalSquare& robotSquare = board[robotLocation.row][robotLocation.col];
	//Robot is in fog
	if (robotSquare.Fog->isPresent())
	{
		robotInFog = true;
	}
	for (int i = 0; i < SHORT_RANGE; i++)
	{
		int row = robotLocation.row - 1 + i;
		for (int j =0; j < SHORT_RANGE; j++)
		{
			int col = robotLocation.col - 1 + j;
			matrix[i][j] = AgentSquare();
			matrix[i][j].convert(board[row][col]);
			AgentSquare& scannedSquare = matrix[i][j];
			//Obscure the agentsquare
			if (scannedSquare.Fog->isPresent() || robotInFog)
			{
				scannedSquare.Rock = &Square::NotPresentInstance;
				scannedSquare.SquareColor = &Square::NotPresentInstance;
				scannedSquare.Robot  = &Square::NotPresentInstance;
				scannedSquare.Wall = &Square::NotPresentInstance;
			}
		}
	}
	return matrix;

}
void GameBoard::testPrintBoard()
{
	
	for (int i = 1; i < BOARD_SIZE + 1; i++)
	{
		for (int j = 1; j < BOARD_SIZE + 1; j++)
		{
			char char1;
			char char2;
			char char3;
			char char4;

			InternalSquare& square = board[i][j];

			if (square.Fog->isPresent() && square.Rock->isPresent())
			{
				char2 = 'X';
			}
			else if (square.Fog->isPresent())
			{
				char2 = 'F';
			}
			else if (square.Rock->isPresent())
			{
				char2 = 'R';
			}
			else
			{
				char2 = '-';
			}

			if (!(square.SquareColor->isPresent()))
			{
				char1 = '-';
			}
			else
			{
				SquareColorContent* colorContent = dynamic_cast<SquareColorContent*>(square.SquareColor);
				if (colorContent == nullptr)
				{
					throw runtime_error("Downcast failure");
				}


				if (colorContent->getColor() == Red)
				{
					char1 = 'R';
				}
				else if (colorContent->getColor() == Blue)
				{
					char1 = 'B';
				}
				else if (colorContent->getColor() == White)
				{
					char1 = 'W';
				}
				else
				{
					char1 = '-';
				}
			}
			
			if (!(square.Robot->isPresent()))
			{
				char3 = '-';
				char4 = '-';
			}
			else
			{
				RobotContent* robotContent = dynamic_cast<RobotContent*>(square.Robot);
				if (robotContent == nullptr)
				{
					throw runtime_error("Downcast failure");
				}
				if (robotContent->getColor() == Blue)
				{
					char3 = 'B';
				}
				else if (robotContent->getColor() == Red)
				{
					char3 = 'R';
				}
				else
				{
					//Not possible
					char3 = '-';
				}

				if (robotContent->getDirection().dRow == Direction::North.dRow && robotContent->getDirection().dCol == Direction::North.dCol)
				{
					// North
					char4 = 'n';
				}
				else if (robotContent->getDirection().dRow == Direction::East.dRow && robotContent->getDirection().dCol == Direction::East.dCol)
				{
					// East
					char4 = 'e';
				}
				else if (robotContent->getDirection().dRow == Direction::South.dRow && robotContent->getDirection().dCol == Direction::South.dCol)
				{
					// South
					char4 = 's';
				}
				else if (robotContent->getDirection().dRow == Direction::West.dRow && robotContent->getDirection().dCol == Direction::West.dCol)
				{
					// West
					char4 = 'w';
				}
				else
				{
					throw runtime_error("Improper direction given to a robot!");
				}
				
			}
			
			cout << char1 << char2 << char3 << char4<< " ";

		}
		cout << endl;


	}
	cout << endl;

}
void GameBoard::testPrintSquare(Location location)
{
	char char1;
	char char2;
	char char3;
	InternalSquare& square = board[location.row][location.col];

	if (square.Fog->isPresent() && square.Rock->isPresent())
	{
		char2 = 'X';
	}
	else if (square.Fog->isPresent())
	{
		char2 = 'F';
	}
	else if (square.Rock->isPresent())
	{
		char2 = 'R';
	}
	else
	{
		char2 = '-';
	}

	if (!(square.SquareColor->isPresent()))
	{
		char1 = '-';
	}
	else
	{
		SquareColorContent* colorContent = dynamic_cast<SquareColorContent*>(square.SquareColor);
		if (colorContent == nullptr)
		{
			throw runtime_error("Downcast failure");
		}


		if (colorContent->getColor() == Red)
		{
			char1 = 'R';
		}
		else if (colorContent->getColor() == Blue)
		{
			char1 = 'B';
		}
		else if (colorContent->getColor() == White)
		{
			char1 = 'W';
		}
		else
		{
			char1 = '-';
		}
	}

	if (!(square.Robot->isPresent()))
	{
		char3 = '-';
	}
	else
	{
		RobotContent* robotContent = dynamic_cast<RobotContent*>(square.Robot);
		if (robotContent == nullptr)
		{
			throw runtime_error("Downcast failure");
		}
		if (robotContent->getColor() == Blue)
		{
			char3 = 'B';
		}
		else if (robotContent->getColor() == Red)
		{
			char3 = 'R';
		}
		else
		{
			//Not possible
			char3 = '-';
		}
	}

	cout << char1 << char2 << char3 << endl;

}

void GameBoard::inncrementTurn()
{
	turnNumberValue++;
}




