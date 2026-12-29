#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "au/GameCore/Player/GovernmentSlotReplacement.cpp.h"

// Linux XP2 RVA 0x2a7ce90
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Player::GovernmentSlotReplacement & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}

#include "au/GameCore/Player/GovernmentTypeSlotModifier.cpp.h"

// Linux XP2 RVA 0x2a7cee0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Player::GovernmentTypeSlotModifier & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
