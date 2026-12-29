#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.h"
namespace GameCore::Player {
inline BeliefYield::BeliefYield()
    : m_eBeliefYield(BeliefYieldTypes(-1)),
      m_eYield(YieldTypes(-1)),
      m_iAmount(0),
      m_iPerXItems(1),
      m_eDistrict(DistrictTypes(-1)) {}
}
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
namespace GameCore::Player {
inline AutoVariableString BeliefYield::toString() const {
    AutoVariableString text;
    text.reserve(0x100);
    text.sprintf("m_eBeliefYield=%i, m_eYield=%i , m_iAmount=%i, m_iPerXItems=%i m_eDistrict=%i",
        m_eBeliefYield, m_eYield, m_iAmount, m_iPerXItems, m_eDistrict);
    return text;
}
}
