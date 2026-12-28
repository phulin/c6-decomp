#pragma once
#include "GameCore/District/AppealYieldChange.hpp"
#include "AutoVariableString.hpp"
namespace GameCore::District {
inline AutoVariableString AppealYieldChange::toString() const {
    AutoVariableString text;
    text.reserve(0x100);
    text.sprintf("m_eYield=%i, m_iMinimumAppeal=%i, m_iYieldChange=%i",
        m_eYield, m_iRequiredAppeal, m_iYieldChange);
    return text;
}
}
