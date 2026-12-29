#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "au/GameCore/Player/GreatWorkObjectTourismModifier.cpp.h"

// Linux XP2 RVA 0x2a7d0c0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Player::GreatWorkObjectTourismModifier & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}

#include "au/GameCore/Player/PolicyFavor.cpp.h"

// Linux XP2 RVA 0x2a7d110
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Player::PolicyFavor & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
