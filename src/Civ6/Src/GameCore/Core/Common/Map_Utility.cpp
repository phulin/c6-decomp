#include "Civ6/Src/GameCore/Core/Common/Map_Utility.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Utility.parts/Direction.auto.inl"

namespace GameCore::Map::Hexspace {

int Direction::ms_iHexDirectionX[6] = {0, 1, 1, 0, -1, -1};
int Direction::ms_iHexDirectionY[6] = {1, 0, -1, -1, 0, 1};
DirectionTypes Direction::ms_eTurnRightDirection[6] = {
    static_cast<DirectionTypes>(1), static_cast<DirectionTypes>(2), static_cast<DirectionTypes>(3),
    static_cast<DirectionTypes>(4), static_cast<DirectionTypes>(5), static_cast<DirectionTypes>(0)};
DirectionTypes Direction::ms_eTurnLeftDirection[6] = {
    static_cast<DirectionTypes>(5), static_cast<DirectionTypes>(0), static_cast<DirectionTypes>(1),
    static_cast<DirectionTypes>(2), static_cast<DirectionTypes>(3), static_cast<DirectionTypes>(4)};

} // namespace GameCore::Map::Hexspace
