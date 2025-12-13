testgameboard: Config.o GameBoard.o Square.o Content.o Util.o TestGameBoard.o
	g++ -g Config.o GameBoard.o Square.o Content.o Util.o TestGameBoard.o -o testgameboard
Config.o: Config.cpp Config.h
	g++ -g -c Config.cpp
GameBoard.o: GameBoard.cpp GameBoard.h
	g++ -g -c GameBoard.cpp
Square.o: Square.cpp Square.h
	g++ -g -c Square.cpp
Content.o: Content.cpp Content.h
	g++ -g -c Content.cpp
Util.o: Util.cpp Util.h
	g++ -g -c Util.cpp
TestGameBoard.o: TestGameBoard.cpp GameBoard.h Config.h
	g++ -g -c TestGameBoard.cpp

clean:
	rm -f *.o testgameboard