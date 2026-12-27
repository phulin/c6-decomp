#include "AutoVariableString.hpp"
#include "GameCore/Player/GovernmentSlot.hpp"
#include "au/GameCore/Player/GovernmentSlot.cpp.h"

namespace GameCore::Player {

// Linux XP2 RVA 0x2a819a0
AutoVariableString GovernmentSlot::toString() const {
    AutoVariableString text;
    text.reserve(0x20);
    text.sprintf("SlotType: %i, Policy Type: %i", m_eSlotType, m_ePolicyType);
    return text;
}

} // namespace GameCore::Player

// Linux XP2 RVA 0x2a7ce40
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Player::GovernmentSlot & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
