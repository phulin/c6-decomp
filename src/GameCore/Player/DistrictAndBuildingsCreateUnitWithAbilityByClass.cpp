#include "GameCore/Player/DistrictAndBuildingsCreateUnitWithAbilityByClass.hpp"
#include "AutoVariableString.hpp"
#include "au/GameCore/Player/DistrictAndBuildingsCreateUnitWithAbilityByClass.cpp.h"

namespace GameCore::Player {





} // namespace GameCore::Player

// Linux XP2 RVA 0x2ae2ec0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Player::DistrictAndBuildingsCreateUnitWithAbilityByClass & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
