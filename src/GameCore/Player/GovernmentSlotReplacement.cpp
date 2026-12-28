#include "AutoVariableString.hpp"
#include "GameCore/Player/GovernmentSlotReplacement.hpp"
#include "au/GameCore/Player/GovernmentSlotReplacement.cpp.h"

namespace GameCore::Player {



} // namespace GameCore::Player

// Linux XP2 RVA 0x2a7ce90
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Player::GovernmentSlotReplacement & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
