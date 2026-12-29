#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "au/GameCore/Player/DistrictCreateYield.cpp.h"

namespace GameCore::Player {

} // namespace GameCore::Player

// Linux XP2 RVA 0x2ae2e20
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Player::DistrictCreateYield & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
