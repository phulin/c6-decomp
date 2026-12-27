#include "GameCore/Map/Hexspace/Direction.hpp"

namespace GameCore::Map::Hexspace {

int Direction::ms_iHexDirectionX[6] = {0, 1, 1, 0, -1, -1};
int Direction::ms_iHexDirectionY[6] = {1, 0, -1, -1, 0, 1};
DirectionTypes Direction::ms_eTurnRightDirection[6] = {
    static_cast<DirectionTypes>(1), static_cast<DirectionTypes>(2), static_cast<DirectionTypes>(3),
    static_cast<DirectionTypes>(4), static_cast<DirectionTypes>(5), static_cast<DirectionTypes>(0)};
DirectionTypes Direction::ms_eTurnLeftDirection[6] = {
    static_cast<DirectionTypes>(5), static_cast<DirectionTypes>(0), static_cast<DirectionTypes>(1),
    static_cast<DirectionTypes>(2), static_cast<DirectionTypes>(3), static_cast<DirectionTypes>(4)};

// Linux XP2 RVA 0x2c482d0
const int* Direction::X() {
    return ms_iHexDirectionX;
}

// Linux XP2 RVA 0x1fe6c50
const int Direction::X(DirectionTypes eDirection) {
    return ms_iHexDirectionX[static_cast<int>(eDirection)];
}

// Linux XP2 RVA 0x2c482e0
const int* Direction::Y() {
    return ms_iHexDirectionY;
}

// Linux XP2 RVA 0x1fe6c60
const int Direction::Y(DirectionTypes eDirection) {
    return ms_iHexDirectionY[static_cast<int>(eDirection)];
}

// Linux XP2 RVA 0x28e12c0
DirectionTypes Direction::TurnRight(int i) {
    return static_cast<unsigned>(i) < 6 ? ms_eTurnRightDirection[i] : DirectionTypes::NO_DIRECTION;
}

// Linux XP2 RVA 0x28e12e0
DirectionTypes Direction::TurnLeft(int i) {
    return static_cast<unsigned>(i) < 6 ? ms_eTurnLeftDirection[i] : DirectionTypes::NO_DIRECTION;
}

// Linux XP2 RVA 0x2424340
DirectionTypes Direction::TurnAround(int iFacingDirection) {
    if (static_cast<unsigned>(iFacingDirection) >= 6) return DirectionTypes::NO_DIRECTION;
    return static_cast<DirectionTypes>((iFacingDirection + 3) % 6);
}

} // namespace GameCore::Map::Hexspace
