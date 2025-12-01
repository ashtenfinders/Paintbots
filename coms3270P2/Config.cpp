#include "Config.h"
#include <string>
//Reading and writing data to a file
#include <fstream>
//Reading and writing data to a string
#include<sstream>
#include<iostream>
#include<cctype>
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

bool Config::checkWhiteSpaceEquals(string& line)
{
	int i = 0;
	while (isspace(line[i]) && i < line.length())
	{
		i++;
	}
	
	int j = line.length();
	while (j > i && isspace(line[j - 1]))
	{
		j--;
	}
	
	//Check if the equals sign has one whitespace character on both sides of it
	if (i == 1 && line.length() - j == 1)
	{
		return true;
	}
	return false;
	
}

string Config::trim(string& line)
{
	int i = 0; 
	while (isspace(line[i]) && i < line.length())
	{
		i++;
	}
	cout << "Whitespace" << i;
	int j = line.length();
	while (j > i && isspace(line[j - 1]))
	{
		j--;
	}
	cout << "Whitespace" << line.length()-j;
	return line.substr(i, j - i);
}

string Config::toLowerCase(string& line)
{
	string newLine;
	for (int i = 0; i < line.length(); i++)
	{
		newLine.append(1, tolower(line[i]));
	}
	return newLine;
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
		line = trim(line);
		line = toLowerCase(line);
		cout << line <<line.length() << endl;

		//Line was blank or all white space or was a comment
		if (line.length() == 0 || line[0] == '#')
		{
			continue;
		}

		//Find the = sign to split keys and values
		int equalPosition = line.find('=');
		string equalsCheck = line.substr(equalPosition - 1, 3);
		if (!checkWhiteSpaceEquals(equalsCheck))
		{
			//Do something
		}
		string key = line.substr(0, equalPosition);
		//Need to account for the spaces infront and behind the = sign

		//string value;

		
		

		

		


		
		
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

