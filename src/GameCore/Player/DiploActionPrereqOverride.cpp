#include "AutoVariableString.hpp"
#include "GameCore/Player/DiploActionPrereqOverride.hpp"
#include "au/GameCore/Player/DiploActionPrereqOverride.cpp.h"

namespace GameCore::Player {



} // namespace GameCore::Player

// Linux XP2 RVA 0x2ab1620
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Player::DiploActionPrereqOverride & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
