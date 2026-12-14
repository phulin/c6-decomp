#pragma once

#include "XP2/Types.hpp"

namespace GameCore::Cache::Map::Hexspace {

class Direction {
public:
    // XP2 declaration 0x278b0e0
    static const int X(GameCore::DirectionTypes eDirection);
    // XP2 declaration 0x278b0f0
    static const int Y(GameCore::DirectionTypes eDirection);
private:
    static int ms_iHexDirectionX[6];
    static int ms_iHexDirectionY[6];
    xp2::Type<"GameCore::DirectionTypes[6]"> ms_eTurnRightDirection;
    xp2::Type<"GameCore::DirectionTypes[6]"> ms_eTurnLeftDirection;
};

} // namespace GameCore::Cache::Map::Hexspace
