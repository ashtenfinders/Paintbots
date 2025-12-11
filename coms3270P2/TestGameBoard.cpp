#include "GameBoard.h"


int main()
{
	//Load config
	GameBoard& g = GameBoard::getInstance("xyzzy");
	g.resetBoard();
	
}