#pragma once
#include "Util.h"
class Content
{
public:
	//Polymorphic and abstract because of 0, meaning content class cannot be instantiated
	//and base classes must implement the method
	virtual bool isPresent() const = 0;

};

class NotPresent : public Content
{
public:
	bool 
};

