#include "Square.h"


//Initialize the static instances
NotPresent Square::NotPresentInstance{};
RockContent Square::RockInstance{};
FogContent Square::FogInstance{};
WallContent Square::WallInstance{};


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
ObscuredSquare::ObscuredSquare() : Square()
{

}

AgentSquare::AgentSquare()
{

}




//An agent square can only be created from an internal square
void AgentSquare::convert(InternalSquare& s)
{
    if (s.SquareColor != &NotPresentInstance)
    {
        SquareColorContent* colorContent = dynamic_cast<SquareColorContent*>(s.SquareColor);
        if (colorContent == nullptr)
        {
            throw runtime_error("Downcast failure");
        }
        else
        {
            agentSquareColor = SquareColorContent(colorContent->getColor());
            SquareColor = &agentSquareColor;
        }
    }
    if (s.Robot != &NotPresentInstance)
    {
        Robot = s.Robot;
    }
    if (s.Fog != &NotPresentInstance)
    {
        Fog = s.Fog;
    }
    if (s.Rock != &NotPresentInstance)
    {
        Rock = s.Rock;
    }
    if (s.Wall != &NotPresentInstance)
    {
        Wall = s.Wall;
    }

}

InternalSquare::InternalSquare()
{
    

}






