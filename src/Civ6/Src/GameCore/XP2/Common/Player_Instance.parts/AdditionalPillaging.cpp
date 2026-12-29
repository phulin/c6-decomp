#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "au/GameCore/Player/AdditionalPillaging.cpp.h"

// Linux XP2 RVA 0x2b32ed0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Player::AdditionalPillaging & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}

#include "au/GameCore/Player/ChopFeatureBehavior.cpp.h"

// Linux XP2 RVA 0x2b32e80
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Player::ChopFeatureBehavior & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
