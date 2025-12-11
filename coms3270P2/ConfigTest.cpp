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
	cout << "Checking bad file name: ";
	try {
		Config config(fileName);
	}
	catch (const FileNotFoundError& e)
	{
		cout << "FAIL" << endl;
		cout << '\t' << e.what() << endl;
		return false;
	}
	cout << "PASS" << endl;
	return true;
}

//Note: This is for a specifc config file, may change it for 
bool CheckingValidConfigFileAllParams()
{
	cout << "Checking valid config file: ";

	try
	{
		string fileName = "validAllParams.txt";
		Config config(fileName);

		if (config.getHitDuration() ==28 && config.getPaintBlobLimit() == 30 && config.getRockLowerBound() ==10
			&& config.getRockUpperBound() ==12 && config.getFogLowerBound() ==3 && config.getFogUpperBound() ==7
			&& config.getLongRangeLimit() ==9)
		{
			cout << "PASS" << endl;
		}
		else
		{
			cout << "FAIL" << endl;
		}

	}
	//Any error from config (runtime_error is parent for the custom exceptions)
	catch (const runtime_error& e)
	{
		cout << "FAIL" << endl;
		cout << '\t' << "Constructor thrown exception: \n" << e.what() << endl;
		return false;
	}
	return true;

}

bool CheckingValidConfigFileMissingParams()
{
	cout << "Checking valid config file, missing parameters: ";

	try
	{
		string fileName = "missing.txt";
		Config config(fileName);
		//The proper changed params plus the defaults
		if (config.getHitDuration() == 20 && config.getRockUpperBound() == 44 && config.getPaintBlobLimit() == 30 &&
			config.getRockLowerBound() == 10 && config.getFogLowerBound() == 5 && config.getFogUpperBound() == 10 &&
			config.getLongRangeLimit() == 30)
		{
			cout << "PASS" << endl;
		}
		else
		{
			cout << "FAIL" << endl;
		}

	}
	catch (const runtime_error& e)
	{
		cout << "FAIL" << endl;
		cout << '\t' << "Constructor thrown exception: \n" << e.what() << endl;
		return false;
	}
}


int InvalidFileNoEquals()
{

	cout << "Checking invalid config file (missing '=') ";

	try
	{
		string fileName = "invalid_no_equals.txt";
		Config config(fileName);
		cout << "FAIL\n\t No exception thrown" << endl;
		return false;
		
	}

	catch (const runtime_error& e)
	{
		cout << "PASS" << endl;
		return true;
	}
}










int main()
{
	cout << "Config Class Unit Tests" << endl;
	string file = "test1.tt";
	//Config config(file);
	CheckFileName(file);
	CheckingValidConfigFileAllParams();
	CheckingValidConfigFileMissingParams();
	InvalidFileNoEquals();


	
	
}