#pragma once
#include "GameCore/Player/ReligionBuildingYieldModifier.hpp"
namespace GameCore::Player {
inline ReligionBuildingYieldModifier::ReligionBuildingYieldModifier()
    : m_eYield(YieldTypes(-1)),
      m_iMultiplier(0),
      m_bFounderOnly(true) {}
}
#include "AutoVariableString.hpp"
namespace GameCore::Player {
inline AutoVariableString ReligionBuildingYieldModifier::toString() const {
    AutoVariableString text;
    text.reserve(0x100);
    text.sprintf("m_eYield=%i , m_iMultiplier=%i, m_bFounderOnly=%i",
        m_eYield, m_iMultiplier, m_bFounderOnly);
    return text;
}
}
