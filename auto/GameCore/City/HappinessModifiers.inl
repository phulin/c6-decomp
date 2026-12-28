#pragma once
#include "GameCore/City/HappinessModifiers.hpp"
#include "AutoVariableString.hpp"
namespace GameCore::City {
inline AutoVariableString HappinessModifiers::toString() const {
    AutoVariableString text;
    text.reserve(0x100);
    text.sprintf("m_eHappinessType=%i, m_eGreatPersonClassType=%i, m_eYieldType=%i, iYieldAmount=%i, iGreatPersondAmount=%i",
        m_eHappinessType, m_eGreatPersonClassType, m_eYieldType, iYieldAmount,
        iGreatPersonAmount);
    return text;
}
}
