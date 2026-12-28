#include "AutoVariableString.hpp"
#include "GameCore/Player/DiplomaticCombatModifier.hpp"
#include "au/GameCore/Player/DiplomaticCombatModifier.cpp.h"

namespace GameCore::Player {



} // namespace GameCore::Player

// Linux XP2 RVA 0x2ab15d0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Player::DiplomaticCombatModifier & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
