#pragma once

#include "Libraries.hpp"

#include "GameCore/DirectionTypes.hpp"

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
