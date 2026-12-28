#include "GameCore/Player/ReligionBuildingYieldModifier.hpp"
#include "AutoVariableString.hpp"
#include "au/GameCore/Player/ReligionBuildingYieldModifier.cpp.h"

namespace GameCore::Player {





} // namespace GameCore::Player

// Linux XP2 RVA 0x2b617e0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Player::ReligionBuildingYieldModifier & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
