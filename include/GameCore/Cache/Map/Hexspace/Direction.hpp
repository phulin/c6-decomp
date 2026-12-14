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
    static GameCore::DirectionTypes ms_eTurnRightDirection[6];
    static GameCore::DirectionTypes ms_eTurnLeftDirection[6];
};

} // namespace GameCore::Cache::Map::Hexspace
