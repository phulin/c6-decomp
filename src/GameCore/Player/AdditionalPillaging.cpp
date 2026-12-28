#include "AutoVariableString.hpp"
#include "GameCore/Player/AdditionalPillaging.hpp"
#include "au/GameCore/Player/AdditionalPillaging.cpp.h"

namespace GameCore::Player {



} // namespace GameCore::Player

// Linux XP2 RVA 0x2b32ed0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Player::AdditionalPillaging & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
