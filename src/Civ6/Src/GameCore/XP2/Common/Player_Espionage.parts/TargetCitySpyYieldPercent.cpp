#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Espionage.h"
#include "au/GameCore/Player/TargetCitySpyYieldPercent.cpp.h"

namespace GameCore::Player {

} // namespace GameCore::Player

// Linux XP2 RVA 0x2af3e80
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Player::TargetCitySpyYieldPercent & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
