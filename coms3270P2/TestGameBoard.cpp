#include "GameBoard.h"


int main()
{
	//Load config
	GameBoard& g = GameBoard::getInstance("xyzzy");
	g.resetBoard();
	g.testPrintBoard();
	g.testPrintSquare(Location(1,1));
	
}