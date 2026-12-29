#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "au/GameCore/Player/CityID.cpp.h"

namespace GameCore::Player {

} // namespace GameCore::Player

// Linux XP2 RVA 0x2d555f0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Player::CityID & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
