#include "GameCore/Player/YieldChangePerEarnedGreatPersonClassOnResourceType.hpp"
#include "AutoVariableString.hpp"
#include "au/GameCore/Player/YieldChangePerEarnedGreatPersonClassOnResourceType.cpp.h"

namespace GameCore::Player {





} // namespace GameCore::Player

// Linux XP2 RVA 0x2b13880
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Player::YieldChangePerEarnedGreatPersonClassOnResourceType & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
