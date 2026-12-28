#include "AutoVariableString.hpp"
#include "GameCore/Player/DiplomaticYieldModifier.hpp"
#include "au/GameCore/Player/DiplomaticYieldModifier.cpp.h"

namespace GameCore::Player {



} // namespace GameCore::Player

// Linux XP2 RVA 0x2ab1530
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Player::DiplomaticYieldModifier & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
