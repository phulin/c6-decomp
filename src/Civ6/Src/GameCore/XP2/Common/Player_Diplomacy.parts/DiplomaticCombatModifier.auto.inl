#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
namespace GameCore::Player {
inline AutoVariableString DiplomaticCombatModifier::toString() const {
    AutoVariableString text;
    text.reserve(0x100);
    text.sprintf("m_eSource=%i, m_iTurnsActive=%i, m_iExtraMoves=%i, m_bReligiousOnly=%i",
        m_eSource, m_iTurnsActive, m_iCombatBonus, m_bReligiousOnly);
    return text;
}
}
