#include "GameLogic.h"


int main(int argc, char* argv[])
{
	if (argc > 4)
	{
		cout << "Too many arguments, only three please." << endl;
		return 0;
	}
	if (argc == 2 || argc == 1)
	{
		cout << "Please input two arguments corresponding to robot types." << endl;
		return 0;
	}

	string redName = argv[1];
	string blueName = argv[2];
	GameLogic& game = GameLogic::getInstance("xyzzy");
	

	if (argc == 4)
	{
		string fileName = argv[3];
		Config c = Config(fileName);
		game.resetGame(c);
	}
	else
	{
		game.resetGame();
	}
	try
	{
		game.playGame(redName, blueName);
	}
	catch (const runtime_error& e)
	{
		cout << e.what() << endl;
		return 0;
	}

	



}