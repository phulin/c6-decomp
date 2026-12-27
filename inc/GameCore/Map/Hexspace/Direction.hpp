#pragma once

#include "Libraries.hpp"

#include "GameCore/DirectionTypes.hpp"

namespace GameCore::Map::Hexspace {

class Direction {
    static int ms_iHexDirectionX[6];
    static int ms_iHexDirectionY[6];
    static GameCore::DirectionTypes ms_eTurnRightDirection[6];
    static GameCore::DirectionTypes ms_eTurnLeftDirection[6];
public:
    // XP2 declaration 0x2c482d0
    static const int * X();
    // XP2 declaration 0x1fe6c50
    static const int X(GameCore::DirectionTypes eDirection);
    // XP2 declaration 0x2c482e0
    static const int * Y();
    // XP2 declaration 0x1fe6c60
    static const int Y(GameCore::DirectionTypes eDirection);
    static GameCore::DirectionTypes * TurnLeft();
    // XP2 declaration 0x28e12e0
    static GameCore::DirectionTypes TurnLeft(int i);
    static GameCore::DirectionTypes * TurnRight();
    // XP2 declaration 0x28e12c0
    static GameCore::DirectionTypes TurnRight(int i);
    // XP2 declaration 0x2424340
    static GameCore::DirectionTypes TurnAround(int iFacingDirection);
};

} // namespace GameCore::Map::Hexspace
