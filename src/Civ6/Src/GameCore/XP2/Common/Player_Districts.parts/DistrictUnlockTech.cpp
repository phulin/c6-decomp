#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "au/GameCore/Player/DistrictUnlockTech.cpp.h"

namespace GameCore::Player {

} // namespace GameCore::Player

// Linux XP2 RVA 0x2ae2f10
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Player::DistrictUnlockTech & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
