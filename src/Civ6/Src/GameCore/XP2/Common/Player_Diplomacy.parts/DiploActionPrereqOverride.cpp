#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "au/GameCore/Player/DiploActionPrereqOverride.cpp.h"

namespace GameCore::Player {

} // namespace GameCore::Player

// Linux XP2 RVA 0x2ab1620
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Player::DiploActionPrereqOverride & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
