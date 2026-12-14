#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Cache::Map::Hexspace {

class Direction {
public:
    // XP2 declaration 0x278b0e0
    static const int X(GameCore::DirectionTypes eDirection);
    // XP2 declaration 0x278b0f0
    static const int Y(GameCore::DirectionTypes eDirection);
private:
    xp2::Type<"int[6]"> ms_iHexDirectionX;
    xp2::Type<"int[6]"> ms_iHexDirectionY;
    xp2::Type<"GameCore::DirectionTypes[6]"> ms_eTurnRightDirection;
    xp2::Type<"GameCore::DirectionTypes[6]"> ms_eTurnLeftDirection;
};

} // namespace xp2::GameCore::Cache::Map::Hexspace
