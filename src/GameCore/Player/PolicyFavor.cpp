#include "GameCore/Player/PolicyFavor.hpp"
#include "AutoVariableString.hpp"
#include "au/GameCore/Player/PolicyFavor.cpp.h"

namespace GameCore::Player {





} // namespace GameCore::Player

// Linux XP2 RVA 0x2a7d110
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Player::PolicyFavor & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
