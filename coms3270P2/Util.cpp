#include "Util.h"


//const Direction North = something
const Util::Direction Util::Direction::North(0, 1);

Util::Direction::Direction(int dRow, int dCol)
{
	this->dRow = dRow;
	this->dCol = dCol;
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






