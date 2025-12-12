#include "ExternalBoardSquare.h"

ExternalBoardSquare::ExternalBoardSquare(const InternalBoardSquare& internalSquare)
{
    visibleInfo = internalSquare.getSquareInfo();
}

SquareInfo ExternalBoardSquare::getSquareInfo() const
{
    return visibleInfo;
}

RobotInfo ExternalBoardSquare::getRobotInfo() const
{
    return visibleInfo.robot;
}
