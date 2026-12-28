#pragma once
#include "GameCore/Player/DiplomaticYieldModifier.hpp"
#include "AutoVariableString.hpp"
namespace GameCore::Player {
inline AutoVariableString DiplomaticYieldModifier::toString() const {
    AutoVariableString text;
    text.reserve(0x100);
    text.sprintf("m_eSource=%i, m_iTurnsActive=%i, m_eYieldType=%i, m_iYieldModifier=%i, m_bStackWithOtherDiploYieldModifiers=%i",
        m_eSource, m_iTurnsActive, m_eYieldType, m_iYieldModifier,
        m_bStackWithOtherDiploYieldModifiers);
    return text;
}
}
