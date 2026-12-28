#include "AutoVariableString.hpp"
#include "GameCore/Player/GovernmentSlot.hpp"
#include "au/GameCore/Player/GovernmentSlot.cpp.h"

namespace GameCore::Player {



} // namespace GameCore::Player

// Linux XP2 RVA 0x2a7ce40
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Player::GovernmentSlot & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
