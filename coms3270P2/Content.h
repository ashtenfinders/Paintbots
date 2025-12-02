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
	bool isPresent() const;
};

class RockContent : public Content
{
public:
	bool isPresent() const;
};
class FogContent : public Content
{
public:
	bool isPresent() const;
};
class WallContent : public Content
{
public:
	bool isPresent() const;
};
class SquareColorContent : public Content
{
private:
	Color color;
	
public:
	SquareColorContent(Color);
	bool isPresent() const;
	Color getColor() const;
	void setColor(Color);
	const SquareColorContent& operator=(const SquareColorContent&);
};

class RobotContent : public Content
{
private:
	Color color;
	Direction direction;
	Color paintColor;
public:
	RobotContent(Color, Direction, Color);
	bool isPresent() const;
	Color getColor() const;
	Direction getDirection() const;
	Color getPaintColor() const;
	void setRobotColor(Color);
	void setRobotDir(Direction);
	void setRobotPaintColor(Color);
};

