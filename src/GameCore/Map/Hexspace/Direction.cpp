#include "GameCore/Map/Hexspace/Direction.hpp"
#include "au/GameCore/Map/Hexspace/Direction.cpp.h"

namespace GameCore::Map::Hexspace {

int Direction::ms_iHexDirectionX[6] = {0, 1, 1, 0, -1, -1};
int Direction::ms_iHexDirectionY[6] = {1, 0, -1, -1, 0, 1};
DirectionTypes Direction::ms_eTurnRightDirection[6] = {
    static_cast<DirectionTypes>(1), static_cast<DirectionTypes>(2), static_cast<DirectionTypes>(3),
    static_cast<DirectionTypes>(4), static_cast<DirectionTypes>(5), static_cast<DirectionTypes>(0)};
DirectionTypes Direction::ms_eTurnLeftDirection[6] = {
    static_cast<DirectionTypes>(5), static_cast<DirectionTypes>(0), static_cast<DirectionTypes>(1),
    static_cast<DirectionTypes>(2), static_cast<DirectionTypes>(3), static_cast<DirectionTypes>(4)};













// Linux XP2 RVA 0x2424340
DirectionTypes Direction::TurnAround(int iFacingDirection) {
    if (static_cast<unsigned>(iFacingDirection) >= 6) return DirectionTypes::NO_DIRECTION;
    return static_cast<DirectionTypes>((iFacingDirection + 3) % 6);
}

} // namespace GameCore::Map::Hexspace
