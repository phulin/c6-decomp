#include "AutoVariableString.hpp"
#include "GameCore/Player/CityWarWeariness.hpp"
#include "au/GameCore/Player/CityWarWeariness.cpp.h"

namespace GameCore::Player {



} // namespace GameCore::Player

// Linux XP2 RVA 0x2ab1490
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Player::CityWarWeariness & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
