#include "GameBoard.h"
#include <iostream>



int main(int argc, char* argv[])
{
	if (argc > 2)
	{
		cout << "Too many arguments, only one please.";
		return 0;
	}
	string filePath = argv[0];
	//Load config
	GameBoard& g = GameBoard::getInstance("xyzzy");
	Config c(filePath);
	g.resetBoard(c);
	g.testPrintBoard();
	//g.testPrintSquare(Location(1,1));
	
}