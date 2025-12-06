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

//Note my current solution is to: Create a new robot content each time an agentsquare is created
//This may or may not be the solution I want,
//Since I am creating objects on the heap here, I need to implement a destructor for AgentSquare
AgentSquare::AgentSquare(Color squareColor, bool rockPresent, bool fogPresent, bool robotPresent, Color robotColor)
{
    //This copies contents from rhs to lhs
    agentSquareColor = SquareColorContent(squareColor);
    SquareColor = &agentSquareColor;


    if (rockPresent)
    {
        Rock = &RockInstance;
    }
    if (fogPresent)
    {
        Fog = &FogInstance;
    }

    //This might not be needed!
    if (robotPresent)
    {
        RobotContent* robotContent = new RobotContent(robotColor, Direction(), robotColor);
        //Upcasting is automatic!
        Robot = robotContent;
    }
}

AgentSquare::AgentSquare(InternalSquare s)
{
    
}

void AgentSquare::convert(InternalSquare& s)
{
    
}

InternalSquare::InternalSquare()
{
    AgentSquare agentSquare(*this);

}






