#include "AutoVariableString.hpp"
#include "GameCore/Player/DiploVisibilityAddition.hpp"
#include "au/GameCore/Player/DiploVisibilityAddition.cpp.h"

namespace GameCore::Player {



} // namespace GameCore::Player

// Linux XP2 RVA 0x2ab1440
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Player::DiploVisibilityAddition & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
