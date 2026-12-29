#pragma once
#include "Civ6/Src/GameCore/Core/Common/Map_Utility.h"
namespace GameCore::Map::Hexspace {
inline const int* Direction::X() {
    return ms_iHexDirectionX;
}
}
namespace GameCore::Map::Hexspace {
inline const int Direction::X(DirectionTypes eDirection) {
    return ms_iHexDirectionX[static_cast<int>(eDirection)];
}
}
namespace GameCore::Map::Hexspace {
inline const int* Direction::Y() {
    return ms_iHexDirectionY;
}
}
namespace GameCore::Map::Hexspace {
inline const int Direction::Y(DirectionTypes eDirection) {
    return ms_iHexDirectionY[static_cast<int>(eDirection)];
}
}
namespace GameCore::Map::Hexspace {
inline DirectionTypes Direction::TurnRight(int i) {
    return static_cast<unsigned>(i) < 6 ? ms_eTurnRightDirection[i] : DirectionTypes::NO_DIRECTION;
}
}
namespace GameCore::Map::Hexspace {
inline DirectionTypes Direction::TurnLeft(int i) {
    return static_cast<unsigned>(i) < 6 ? ms_eTurnLeftDirection[i] : DirectionTypes::NO_DIRECTION;
}
}
namespace GameCore::Map::Hexspace {
inline DirectionTypes Direction::TurnAround(int iFacingDirection) {
    if (static_cast<unsigned>(iFacingDirection) >= 6) return DirectionTypes::NO_DIRECTION;
    return static_cast<DirectionTypes>((iFacingDirection + 3) % 6);
}
}
