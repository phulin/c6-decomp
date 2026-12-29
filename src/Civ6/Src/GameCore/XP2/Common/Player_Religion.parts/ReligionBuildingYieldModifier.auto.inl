#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.h"
namespace GameCore::Player {
inline ReligionBuildingYieldModifier::ReligionBuildingYieldModifier()
    : m_eYield(YieldTypes(-1)),
      m_iMultiplier(0),
      m_bFounderOnly(true) {}
}
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
namespace GameCore::Player {
inline AutoVariableString ReligionBuildingYieldModifier::toString() const {
    AutoVariableString text;
    text.reserve(0x100);
    text.sprintf("m_eYield=%i , m_iMultiplier=%i, m_bFounderOnly=%i",
        m_eYield, m_iMultiplier, m_bFounderOnly);
    return text;
}
}
