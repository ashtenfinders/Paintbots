#pragma once

//Note I removed the Util class that this enum used to be inside of!
enum Color
{
	Red, 
	White, 
	Blue, 
	None
};

//Adding a location to a direction operator overload!

//Members are public by default in a struct!
struct Location
{
	int row;
	int col;

	//Creates the 0,0 location, default constructor 
	Location();
	//Create the location based on params
	Location(int, int);
	//Location x = Location + Location. Note: That this is a method called on this because 
	//it is a member method. this is the left hand operand. 
	//The const in the parameter means the right hand side does not get modified 
	//and the const on the method means that no members can be modified, only constant methods can be called
	Location operator+(const Location&) const;
	Location operator-(const Location&) const;

	bool operator==(const Location&) const;
	bool operator!=(const Location&) const;
};
Location operator+(const Location&, const Direction&);


struct Direction
{
	int dRow;
	int dCol;

	//These must be set in the constructors initializer list
	//For example: 
	//A(int value) : x(value)

	//North is dRow = -1 and dCol = 0
	static const Direction North;
	static const Direction East;
	static const Direction South;
	static const Direction West;

	Direction();
	Direction(const Direction&);
	Direction(int, int);

	// Return the direction that is the direction to the left. Left of North is West.
	Direction RotateLeft() const;
	// Return the Direction that is the direction to the right. Right of North is East.
	Direction RotateRight() const;
	// Return the Direction that is the direction opposite.Opposite of North is South.
	Direction Rotate180() const;



};

