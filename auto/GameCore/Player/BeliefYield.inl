#pragma once
#include "GameCore/Player/BeliefYield.hpp"
namespace GameCore::Player {
inline BeliefYield::BeliefYield()
    : m_eBeliefYield(BeliefYieldTypes(-1)),
      m_eYield(YieldTypes(-1)),
      m_iAmount(0),
      m_iPerXItems(1),
      m_eDistrict(DistrictTypes(-1)) {}
}
