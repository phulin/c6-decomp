#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "au/GameCore/Player/DiplomaticCombatModifier.cpp.h"

namespace GameCore::Player {

} // namespace GameCore::Player

// Linux XP2 RVA 0x2ab15d0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Player::DiplomaticCombatModifier & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
