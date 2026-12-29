#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "au/GameCore/Player/DiplomaticMovementModifier.cpp.h"

namespace GameCore::Player {

} // namespace GameCore::Player

// Linux XP2 RVA 0x2ab1580
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Player::DiplomaticMovementModifier & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
