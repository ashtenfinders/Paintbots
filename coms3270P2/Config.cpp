#include "Config.h"
#include <string>
//Reading and writing data to a file
#include <fstream>
//Reading and writing data to a string
#include<sstream>
#include<iostream>
using namespace std;



//Defaul configuration values
Config::Config()
{
	hitDuration = 20;
	paintBlobLimit = 30;
	rockLowerBound = 10;
	rockUpperBound = 20;
	fogLowerBound = 5;
	fogUpperBound = 10;
	longRangeLimit = 30;


}

//Note string& is a reference!!
Config::Config(string& filePath)
{
	parseFile(filePath);
}

void Config::parseFile(string& filePath)
{
	
	//ifstream* inputFile = new ifstream(filePath);
	//^^Creates ifstream object on the heap and gives us a pointer on the stack called input file
	//This is creating an ifstream object with inputFile as the name on the stack!
	ifstream inputFile(filePath);
	if (!inputFile.is_open())
	{
		//Handle error
		throw runtime_error("File Not Found At: " + filePath);
	}
	string line;
	while (getline(inputFile, line))
	{
		//Prints the line + new line
		cout << line << endl;
	}

	inputFile.close();


}


int Config::getHitDuration() const 
{
	return hitDuration;
}
int Config::getPaintBlobLimit() const {
	return paintBlobLimit;
}
int Config::getRockLowerBound() const 
{
	return rockLowerBound;
}
int Config::getRockUpperBound() const 
{
	return rockUpperBound;

}
int Config::getFogLowerBound() const
{
	return fogLowerBound;

}
int Config::getFogUpperBound() const
{
	return fogUpperBound;

}
int Config::getLongRangeLimit() const
{
	return longRangeLimit;
}

