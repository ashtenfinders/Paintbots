#include "Content.h"



SquareColorContent::SquareColorContent(Color color)
{
	this->color = color;
}
Color SquareColorContent::getColor() const
{
	return color;
}

void SquareColorContent::setColor(Color color)
{
	this->color = color;
}
//const means that the returned reference cannot have its members modified, for this method means cannot chain
const SquareColorContent& SquareColorContent::operator=(const SquareColorContent& squareColorContent) 
{  
    
	if (this == &squareColorContent)
	{
		return *this;
	}
	color = squareColorContent.getColor();  
	//Dereferencing this* gives us an object reference, this is same for any pointers to custom types
    return *this;  
}


RobotContent::RobotContent(Color color, Direction direction, Color paintColor)
{
	this->color = color;
	this->direction = direction;
	this->paintColor = paintColor;
}
Color RobotContent::getColor() const
{
	return color;
}
Direction RobotContent::getDirection() const
{
	return direction;
}
Color RobotContent::getPaintColor() const
{
	return paintColor;
}
void RobotContent::setRobotColor(Color color)
{
	this->color = color;
}
void RobotContent::setRobotDir(Direction direction)
{
	this->direction = direction;
}
void RobotContent::setRobotPaintColor(Color color)
{
	paintColor = color;
}

bool NotPresent::isPresent() const
{
	return false;
}

bool RockContent::isPresent() const
{
	return true;
}
bool FogContent::isPresent() const
{
	return true;
}
bool WallContent::isPresent() const
{
	return true;
}
bool SquareColorContent::isPresent() const
{
	return true;
}
bool RobotContent::isPresent() const
{
	return true;
}
