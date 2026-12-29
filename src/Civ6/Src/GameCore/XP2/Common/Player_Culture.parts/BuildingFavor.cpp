#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "au/GameCore/Player/BuildingFavor.cpp.h"

namespace GameCore::Player {

} // namespace GameCore::Player

// Linux XP2 RVA 0x2a7d160
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Player::BuildingFavor & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
