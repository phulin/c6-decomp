#include "GameCore/Player/DistrictUnlockCivic.hpp"
#include "AutoVariableString.hpp"
#include "au/GameCore/Player/DistrictUnlockCivic.cpp.h"

namespace GameCore::Player {





} // namespace GameCore::Player

// Linux XP2 RVA 0x2ae2f60
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Player::DistrictUnlockCivic & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
