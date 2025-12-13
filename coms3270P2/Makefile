paintbots: GameLogic.o GameBoard.o RobotAgentRoster.o Square.o Util.o TestAgents.o PaintBot.o Content.o Config.o BeatRandom.o
	g++ -g GameLogic.o GameBoard.o RobotAgentRoster.o Square.o Util.o TestAgents.o PaintBot.o Content.o Config.o BeatRandom.o -o paintbots
GameLogic.o: GameLogic.cpp GameLogic.h RobotAgentRoster.h TestAgents.h RobotAgent.h
	g++ -g -c GameLogic.cpp
GameBoard.o: GameBoard.h GameBoard.cpp
	g++ -g -c GameBoard.cpp
RobotAgentRoster.o: RobotAgentRoster.h RobotAgentRoster.cpp BeatRandom.h
	g++ -g -c RobotAgentRoster.cpp
Square.o: Square.cpp Square.h
	g++ -g -c Square.cpp
Util.o: Util.h Util.cpp
	g++ -g -c Util.cpp
TestAgents.o: TestAgents.h TestAgents.cpp
	g++ -g -c TestAgents.cpp
PaintBot.o: GameLogic.h PaintBot.cpp
	g++ -g -c PaintBot.cpp
Content.o: Content.h Content.cpp
	g++ -g -c Content.cpp
Config.o: Config.h Config.cpp
	g++ -g -c Config.cpp
BeatRandom.o: BeatRandom.h BeatRandom.cpp
	g++ -g -c BeatRandom.cpp

clean:
	rm -f *.o paintbots