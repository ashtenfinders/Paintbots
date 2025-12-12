#include "GameLogic.h"

void GameLogic::resetGame()
{

}

void GameLogic::resetGame(Config c)
{

}

GameLogic::GameLogic()
	: gameBoard(GameBoard::getInstance("xyzzy")) // Initialize the gameBoard reference
{
}


void GameLogic::playGame(string redname, string bluename)
{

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