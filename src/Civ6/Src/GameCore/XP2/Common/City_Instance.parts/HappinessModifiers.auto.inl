#pragma once
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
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
