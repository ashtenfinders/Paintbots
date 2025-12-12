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
    if (s.SquareColor->isPresent())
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
    if (s.Robot->isPresent())
    {
        Robot = s.Robot;
    }
    if (s.Fog->isPresent())
    {
        Fog = s.Fog;
    }
    if (s.Rock->isPresent())
    {
        Rock = s.Rock;
    }
    if (s.Wall->isPresent())
    {
        Wall = s.Wall;
    }

}

void InternalSquare::setRobot(Color robotColor, Direction direction, Color paintColor)
{
    RobotInstance = RobotContent(robotColor, direction, paintColor);
    Robot = &RobotInstance;
}

void InternalSquare::setSquareColor(Color color)
{
    internalSquareColor = SquareColorContent(color);
    SquareColor = &internalSquareColor;
}


InternalSquare::InternalSquare()
{
    

}






