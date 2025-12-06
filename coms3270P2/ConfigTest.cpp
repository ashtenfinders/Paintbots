#include "Config.h"
#include <string>
#include<iostream>





//Several Functions which test various issues that could happen in Config class code
bool DefaultConstructorCheck()
{
	cout << "Checking default constructor: ";
	Config config{};
	if (config.getFogLowerBound() == 5 &&
		config.getFogUpperBound() == 10 &&
		config.getLongRangeLimit() == 30 &&
		config.getRockUpperBound() == 20 &&
		config.getRockLowerBound() == 10 &&
		config.getPaintBlobLimit() == 30 &&
		config.getHitDuration() == 20)
	{
		cout << "PASS" << endl;
		return true;
	}
	cout << "Fail" << endl;
	cout << "Incorrect default values" << endl;
	return false;
}

bool CheckFileName(string& fileName)
{
	cout << "Checking bad file name";
	try {
		Config config(fileName);
	}
	catch (const runtime_error& e)
	{
		

	}
	

}








int main()
{
	cout << "Config Class Unit Tests" << endl;
	string file = "test1.txt";
	Config config(file);
	
	
}