#include "GameCore/Player/CultureBombTrigger.hpp"
#include "AutoVariableString.hpp"
#include "au/GameCore/Player/CultureBombTrigger.cpp.h"

namespace GameCore::Player {





} // namespace GameCore::Player

// Linux XP2 RVA 0x2a7cfd0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Player::CultureBombTrigger & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
