#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "au/GameCore/Player/BeliefYield.cpp.h"

// Linux XP2 RVA 0x2b61790
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Player::BeliefYield & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}

#include "au/GameCore/Player/ReligionBuildingYieldModifier.cpp.h"

// Linux XP2 RVA 0x2b617e0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Player::ReligionBuildingYieldModifier & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
