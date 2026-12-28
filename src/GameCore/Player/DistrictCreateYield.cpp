#include "GameCore/Player/DistrictCreateYield.hpp"
#include "AutoVariableString.hpp"
#include "au/GameCore/Player/DistrictCreateYield.cpp.h"

namespace GameCore::Player {





} // namespace GameCore::Player

// Linux XP2 RVA 0x2ae2e20
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Player::DistrictCreateYield & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
