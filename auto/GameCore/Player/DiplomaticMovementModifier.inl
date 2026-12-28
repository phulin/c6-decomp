#pragma once
#include "GameCore/Player/DiplomaticMovementModifier.hpp"
#include "AutoVariableString.hpp"
namespace GameCore::Player {
inline AutoVariableString DiplomaticMovementModifier::toString() const {
    AutoVariableString text;
    text.reserve(0x100);
    text.sprintf("m_eSource=%i, m_iTurnsActive=%i, m_iExtraMoves=%i",
        m_eSource, m_iTurnsActive, m_iExtraMoves);
    return text;
}
}
