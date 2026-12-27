#include "AutoVariableString.hpp"
#include "GameCore/Player/CityID.hpp"
#include "au/GameCore/Player/CityID.cpp.h"

namespace GameCore::Player {





} // namespace GameCore::Player

// Linux XP2 RVA 0x2d555f0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Player::CityID & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
