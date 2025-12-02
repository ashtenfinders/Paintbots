#include "Square.h"

//Initialize the static instances
NotPresent NotPresentInstance{};
RockContent RockInstance{};
FogContent FogInstance{};
WallContent WallInstance{};


Square::Square()
{
    Rock = &NotPresentInstance;
    Fog = &NotPresentInstance;
    SquareColor = &NotPresentInstance;
    Robot = &NotPresentInstance;
    Wall = &NotPresentInstance;
}

//Explicity call the base constructor, note that the derived classes default constructor is always called when constructing 
//derived objects so this is not nescessary
//ObscuredSquare::ObscuredSquare() : Square()
//{

//}


AgentSquare::AgentSquare(Color squareColor, bool rockPresent, bool fogPresent, bool robotPresent, Color robotColor)
{

}
AgentSquare::AgentSquare(InternalSquare s)
{

}

void AgentSquare::convert(InternalSquare& s)
{

}






