#include "InternalBoardSquare.h"

InternalBoardSquare::InternalBoardSquare() : content(EMPTY),
squareColor(WHITE),
robotPresent(false),
robotColor(WHITE)
{
}

SquareInfo InternalBoardSquare::getSquareInfo() const
{
    SquareInfo info;
    info.content = content;
    info.color = squareColor;
    info.robot = getRobotInfo();
    return info;
}

RobotInfo InternalBoardSquare::getRobotInfo() const
{
    RobotInfo info;
    info.robotPresent = robotPresent;
    info.color = robotColor;
    return info;
}

void InternalBoardSquare::setContent(PBSquareContent c)
{
    content = c;

}

void InternalBoardSquare::setColor(PBColor c)
{
    squareColor = c;

}

void InternalBoardSquare::setRobot(bool present, PBColor color)
{
    robotPresent = present;
    robotColor = color;
}
