#pragma once
class Config
{
public:

	//Creates a config object with default values
	Config();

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

