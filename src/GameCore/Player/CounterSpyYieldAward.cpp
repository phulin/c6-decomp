#include "AutoVariableString.hpp"
#include "GameCore/Player/CounterSpyYieldAward.hpp"
#include "au/GameCore/Player/CounterSpyYieldAward.cpp.h"

namespace GameCore::Player {



} // namespace GameCore::Player

// Linux XP2 RVA 0x2af3e30
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Player::CounterSpyYieldAward & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
