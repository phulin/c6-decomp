#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.h"
namespace GameCore::Player {
inline DistrictCreateYield::DistrictCreateYield()
    : m_eDistrict(static_cast<decltype(m_eDistrict)>(-1)), m_eYield(static_cast<decltype(m_eYield)>(-1)), m_iAmount(0), m_bYieldBasedOnAppeal(false),
      m_bMustReplaceImprovement(false), m_eImprovement(static_cast<decltype(m_eImprovement)>(-1)) {}
}
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
namespace GameCore::Player {
inline AutoVariableString DistrictCreateYield::toString() const {
    AutoVariableString text;
    text.reserve(0x100);
    text.sprintf("m_eDistrict=%i, m_eYield=%i , m_iAmount=%i, m_eImprovementType=%i",
        m_eDistrict, m_eYield, m_iAmount, m_eImprovement);
    return text;
}
}
