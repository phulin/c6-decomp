#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "au/GameCore/Player/GovernmentSlot.cpp.h"

namespace GameCore::Player {

} // namespace GameCore::Player

// Linux XP2 RVA 0x2a7ce40
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Player::GovernmentSlot & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
