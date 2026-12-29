#include "Civ6/Src/GameCore/XP2/Common/Player_GreatPeoplePoints.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "au/GameCore/Player/YieldChangePerEarnedGreatPersonClassOnResourceType.cpp.h"

namespace GameCore::Player {

} // namespace GameCore::Player

// Linux XP2 RVA 0x2b13880
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Player::YieldChangePerEarnedGreatPersonClassOnResourceType & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
