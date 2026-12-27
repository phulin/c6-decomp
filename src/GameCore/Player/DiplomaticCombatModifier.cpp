#include "AutoVariableString.hpp"
#include "GameCore/Player/DiplomaticCombatModifier.hpp"
#include "au/GameCore/Player/DiplomaticCombatModifier.cpp.h"

namespace GameCore::Player {

// Linux XP2 RVA 0x2ab8e60
AutoVariableString DiplomaticCombatModifier::toString() const {
    AutoVariableString text;
    text.reserve(0x100);
    text.sprintf("m_eSource=%i, m_iTurnsActive=%i, m_iExtraMoves=%i, m_bReligiousOnly=%i",
        m_eSource, m_iTurnsActive, m_iCombatBonus, m_bReligiousOnly);
    return text;
}

} // namespace GameCore::Player

// Linux XP2 RVA 0x2ab15d0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Player::DiplomaticCombatModifier & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
