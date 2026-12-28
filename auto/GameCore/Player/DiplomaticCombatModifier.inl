#pragma once
#include "GameCore/Player/DiplomaticCombatModifier.hpp"
#include "AutoVariableString.hpp"
namespace GameCore::Player {
inline AutoVariableString DiplomaticCombatModifier::toString() const {
    AutoVariableString text;
    text.reserve(0x100);
    text.sprintf("m_eSource=%i, m_iTurnsActive=%i, m_iExtraMoves=%i, m_bReligiousOnly=%i",
        m_eSource, m_iTurnsActive, m_iCombatBonus, m_bReligiousOnly);
    return text;
}
}
