#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "au/GameCore/Player/DiploVisibilityAddition.cpp.h"

namespace GameCore::Player {

} // namespace GameCore::Player

// Linux XP2 RVA 0x2ab1440
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Player::DiploVisibilityAddition & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
