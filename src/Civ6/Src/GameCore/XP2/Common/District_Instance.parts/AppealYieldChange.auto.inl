#pragma once
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
namespace GameCore::District {
inline AutoVariableString AppealYieldChange::toString() const {
    AutoVariableString text;
    text.reserve(0x100);
    text.sprintf("m_eYield=%i, m_iMinimumAppeal=%i, m_iYieldChange=%i",
        m_eYield, m_iRequiredAppeal, m_iYieldChange);
    return text;
}
}
