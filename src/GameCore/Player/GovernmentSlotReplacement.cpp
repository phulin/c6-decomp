#include "AutoVariableString.hpp"
#include "GameCore/Player/GovernmentSlotReplacement.hpp"
#include "au/GameCore/Player/GovernmentSlotReplacement.cpp.h"

namespace GameCore::Player {

// Linux XP2 RVA 0x2a81a00
AutoVariableString GovernmentSlotReplacement::toString() const {
    AutoVariableString text;
    text.reserve(0x20);
    text.sprintf("Replaced Slot: %d, Added Slot: %d", m_eReplacedSlotType, m_eAddedSlotType);
    return text;
}

} // namespace GameCore::Player

// Linux XP2 RVA 0x2a7ce90
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Player::GovernmentSlotReplacement & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
