#include "AutoVariableString.hpp"
#include "GameCore/Player/HeroClaimData.hpp"
#include "au/GameCore/Player/HeroClaimData.cpp.h"

namespace GameCore::Player {





} // namespace GameCore::Player

// Linux XP2 RVA 0x269e010
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Player::HeroClaimData & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
