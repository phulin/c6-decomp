#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Cache::Map::Hexspace {

// XP2 declaration 0x278b0c0
int PlotXToX(int iX, int iY);
// XP2 declaration 0x278b100
int XToPlotX(int iHexspaceX, int iHexspaceY);

} // namespace GameCore::Cache::Map::Hexspace

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Cache::Map::Hexspace {

class Direction {
    static int ms_iHexDirectionX[6];
    static int ms_iHexDirectionY[6];
    static GameCore::DirectionTypes ms_eTurnRightDirection[6];
    static GameCore::DirectionTypes ms_eTurnLeftDirection[6];
public:
    static const int * X();
    // XP2 declaration 0x278b0e0
    static const int X(GameCore::DirectionTypes eDirection);
    static const int * Y();
    // XP2 declaration 0x278b0f0
    static const int Y(GameCore::DirectionTypes eDirection);
    static GameCore::DirectionTypes * TurnLeft();
    static GameCore::DirectionTypes TurnLeft(int);
    static GameCore::DirectionTypes * TurnRight();
    static GameCore::DirectionTypes TurnRight(int);
};

} // namespace GameCore::Cache::Map::Hexspace
