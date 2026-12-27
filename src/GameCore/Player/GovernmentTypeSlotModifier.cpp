#include "AutoVariableString.hpp"
#include "GameCore/Player/GovernmentTypeSlotModifier.hpp"
#include "au/GameCore/Player/GovernmentTypeSlotModifier.cpp.h"

namespace GameCore::Player {

// Linux XP2 RVA 0x2a81a60
AutoVariableString GovernmentTypeSlotModifier::toString() const {
    AutoVariableString text;
    text.reserve(0x20);
    text.sprintf("Govt Type: %i, SlotType: %i, Delta: %i",
        m_eGovernmentType, m_eSlotType, m_iDelta);
    return text;
}

} // namespace GameCore::Player

// Linux XP2 RVA 0x2a7cee0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Player::GovernmentTypeSlotModifier & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
