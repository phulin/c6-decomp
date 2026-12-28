#include "AutoVariableString.hpp"
#include "GameCore/Player/GreatPersonEarnedBoost.hpp"
#include "au/GameCore/Player/GreatPersonEarnedBoost.cpp.h"

namespace GameCore::Player {



} // namespace GameCore::Player

// Linux XP2 RVA 0x2b138d0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Player::GreatPersonEarnedBoost & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
