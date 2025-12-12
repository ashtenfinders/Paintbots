#pragma once
#include <string>
#include <stdexcept> 

using namespace std;

//Special exceptions to make tests easier for config parsing
class FileNotFoundError : public runtime_error {
public:
	explicit FileNotFoundError(const std::string& msg)
		: runtime_error(msg) {
	}
};

class InvalidConfigValueError : public std::runtime_error {
public:
	explicit InvalidConfigValueError(const std::string& msg)
		: std::runtime_error(msg) {}
};

class BadConfigFormatError : public std::runtime_error {
public:
	explicit BadConfigFormatError(const std::string& msg)
		: std::runtime_error(msg) {}
};



class Config
{
private:
	int hitDuration;
	int paintBlobLimit;
	int rockLowerBound;
	int rockUpperBound;
	int fogLowerBound;
	int fogUpperBound;
	int longRangeLimit;

	void parseFile(string& filePath);
	string trim(string& line);
	string toLowerCase(string& line);
	bool checkKey(string& line);
	bool checkValue(string& line);



public:

	//Creates a config object with default values
	Config();
	//Must throw an error if the file does not exist or if the file is not in the proper format
	Config(string& filePath);



	//Another constructor that takes in a file name
	//Constructor to throw the error if file not in correct format


	int getHitDuration() const;
	int getPaintBlobLimit() const;
	int getRockLowerBound() const;
	int getRockUpperBound() const;
	int getFogLowerBound() const;
	int getFogUpperBound() const;
	int getLongRangeLimit() const;



};
