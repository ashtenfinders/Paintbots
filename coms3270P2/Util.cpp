#include "Util.h"

//const Direction North()
//Up
const Util::Direction Util::Direction::North(-1, 0);
//Down
const Util::Direction Util::Direction::South(1, 0);
//Left
const Util::Direction Util::Direction::West(0, -1);
//Right
const Util::Direction Util::Direction::East(0, 1);


Util::Direction::Direction(int dRow, int dCol)
{
	this->dRow = dRow;
	this->dCol = dCol;
}
Util::Direction::Direction()
{
	dRow = North.dRow;
	dCol = North.dCol;
}
//Copy constructor
Util::Direction::Direction(const Direction& direction)
{
	dRow = direction.dRow;
	dCol = direction.dCol;
}

Util::Direction Util::Direction::RotateLeft() const
{
	//North
	if (dRow == North.dRow && dCol == North.dCol)
	{
		return West;
	}
	else if (dRow == West.dRow && dCol == West.dCol)
	{
		return South;
	}
	else if (dRow == East.dRow && dCol == East.dCol)
	{
		return North;
	}
	else if (dRow == South.dRow && dCol == South.dCol)
	{
		return East;
	}
	else
	{
		//Return something!
	}
}
Util::Direction Util::Direction::RotateRight() const
{
	//North
	if (dRow == North.dRow && dCol == North.dCol)
	{
		return East;
	}
	else if (dRow == West.dRow && dCol == West.dCol)
	{
		return North;
	}
	else if (dRow == East.dRow && dCol == East.dCol)
	{
		return South;
	}
	else if (dRow == South.dRow && dCol == South.dCol)
	{
		return West;
	}
	else
	{
		//Return something!
	}
}
Util::Direction Util::Direction::Rotate180() const
{
	//North
	if (dRow == North.dRow && dCol == North.dCol)
	{
		return South;
	}
	else if (dRow == West.dRow && dCol == West.dCol)
	{
		return East;
	}
	else if (dRow == East.dRow && dCol == East.dCol)
	{
		return West;
	}
	else if (dRow == South.dRow && dCol == South.dCol)
	{
		return North;
	}
	else
	{
		//Return something!
	}
}



Util::Location::Location()
{
	row = 0;
	col = 0;
}

Util::Location::Location(int row, int col)
{
	this->row = row;
	this->col = col;
}

Util::Location Util::Location::operator+(const Location& location) const
{
	return Location(row + location.row, col + location.col);
}

Util::Location Util::Location::operator-(const Location& location) const
{
	return Location(row - location.row, col - location.col);
}

bool Util::Location::operator==(const Location& location) const
{
	if (row == location.row && col == location.col)
	{
		return true;
	}
	return false;
}
bool Util::Location::operator!=(const Location& location) const
{
	//Use the operator == method!
	return !(this->operator==(location));
}






