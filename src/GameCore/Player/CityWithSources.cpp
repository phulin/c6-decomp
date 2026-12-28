#include "GameCore/Player/CityWithSources.hpp"
#include "AutoVariableString.hpp"
#include "au/GameCore/Player/CityWithSources.cpp.h"

namespace GameCore::Player {





} // namespace GameCore::Player

// Linux XP2 RVA 0x2af3d90
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Player::CityWithSources & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
