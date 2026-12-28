#include "AutoVariableString.hpp"
#include "GameCore/Player/GovernmentTypeSlotModifier.hpp"
#include "au/GameCore/Player/GovernmentTypeSlotModifier.cpp.h"

namespace GameCore::Player {



} // namespace GameCore::Player

// Linux XP2 RVA 0x2a7cee0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Player::GovernmentTypeSlotModifier & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
