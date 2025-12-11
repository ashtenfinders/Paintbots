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

void GameBoard::resetBoard()
{

}

Square& getSquareContent(const Location& location)
{

}



