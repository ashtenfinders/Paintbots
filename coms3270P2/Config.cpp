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
	//When the constructor throws no instance of the object is created!!
	try {
		parseFile(filePath);
	}
	catch (const FileNotFoundError& e)
	{
		throw e;
	}
	catch (const InvalidConfigValueError& e)
	{
		throw e;
	}
	catch (const BadConfigFormatError& e)
	{
		throw e;
	}
	
}

bool Config::checkValue(string& line)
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
	line = line.substr(i, j - i);
	if (i > 1)
	{
		return false;
	}
	return true;
}
bool Config::checkKey(string& line)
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
	line = line.substr(i, j - i);
	if (line.length() - j > 1)
	{
		
		return false;
	}
	return true;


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
	
	int j = line.length();
	while (j > i && isspace(line[j - 1]))
	{
		j--;
	}
	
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
	//Initialize the defaults
	hitDuration = 20;
	paintBlobLimit = 30;
	rockLowerBound = 10;
	rockUpperBound = 20;
	fogLowerBound = 5;
	fogUpperBound = 10;
	longRangeLimit = 30;
	//ifstream* inputFile = new ifstream(filePath);
	//^^Creates ifstream object on the heap and gives us a pointer on the stack called input file
	//This is creating an ifstream object with inputFile as the name on the stack!
	ifstream inputFile(filePath);
	if (!inputFile.is_open())
	{
		throw FileNotFoundError("File Not Found At: " + filePath);
	}
	string line;
	while (getline(inputFile, line))
	{
		line = trim(line);
		line = toLowerCase(line);
		

		//Line was blank or all white space or was a comment
		if (line.length() == 0 || line[0] == '#')
		{
			continue;
		}

		//Find the = sign to split keys and values
		int equalPosition = line.find('=');
		//Then there was no = sign in the valid line, not a comment or whitespace, then the file is invalid
		if (equalPosition == false)
		{
			throw BadConfigFormatError("Invalid key/value line format: " + line);
		}
		
		string key = line.substr(0, equalPosition);
		string value = line.substr(equalPosition + 1, line.length() - equalPosition);
		//Means that more than one space is between the key or value and the = sign, bad config
		if (!checkKey(key) || !checkValue(value))
		{
			//throw BadConfigFormatError("Invalid key/value pair format: " + line);
		}
		int intVal;
		try
		{
			//Int to string
			intVal = stoi(value);
		}
		catch (const invalid_argument& e)
		{
			throw InvalidConfigValueError("Unable to convert value to integer: " + line);
		}
		catch (const out_of_range& e)
		{
			throw InvalidConfigValueError("Unable to convert value to integer: " + line);
		}


		if (key == "hit_duration")
		{
			
			hitDuration = intVal;
		}
		else if (key == "paintblob_limit")
		{
			paintBlobLimit = intVal;
		}
		else if (key == "rock_lower_bound")
		{
			rockLowerBound = intVal;
		}
		else if (key == "rock_upper_bound")
		{
			rockUpperBound = intVal;
		}
		else if (key == "fog_lower_bound")
		{
			fogLowerBound = intVal;
		}
		else if (key == "fog_upper_bound")
		{
			fogUpperBound = intVal;
		}
		else if (key == "long_range_limit")
		{
			longRangeLimit = intVal;
		}
		//If it is not one of these just skip the line?
		else
		{
			//Unknown key, just skip and continue
			continue;
		}
		
	}
	//Validation 
	if (rockLowerBound < 0 || rockUpperBound < rockLowerBound)
	{
		throw InvalidConfigValueError("Improper rock bounds.");
	}
	if (fogLowerBound < 0 || fogUpperBound < fogLowerBound)
	{
		throw InvalidConfigValueError("Improper fog bounds.");
	}
	if (hitDuration < 0 || paintBlobLimit < 0 || longRangeLimit < 0)
	{
		throw InvalidConfigValueError("Negative config values.");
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

