testconfig: Config.o ConfigTest.o
	g++ -g Config.o ConfigTest.o -o testconfig
Config.o: Config.cpp Config.h
	g++ -g -c Config.cpp
ConfigTest.o: ConfigTest.cpp Config.h
	g++ -g -c ConfigTest.cpp

clean:
	rm -f *.o testconfig
	