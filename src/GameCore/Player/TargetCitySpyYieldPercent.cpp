#include "AutoVariableString.hpp"
#include "GameCore/Player/TargetCitySpyYieldPercent.hpp"
#include "au/GameCore/Player/TargetCitySpyYieldPercent.cpp.h"

namespace GameCore::Player {



} // namespace GameCore::Player

// Linux XP2 RVA 0x2af3e80
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Player::TargetCitySpyYieldPercent & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
