#pragma once

#include "Libraries.hpp"

class AutoVariableString;

#include "GameCore/BeliefYieldTypes.hpp"
#include "GameCore/DistrictTypes.hpp"
#include "GameCore/YieldTypes.hpp"

namespace GameCore::Player {

struct BeliefYield {
    GameCore::BeliefYieldTypes m_eBeliefYield;
    GameCore::YieldTypes m_eYield;
    int m_iAmount;
    int m_iPerXItems;
    GameCore::DistrictTypes m_eDistrict;
    // XP2 declaration 0x2b62500
    BeliefYield();
    // XP2 declaration 0x2b627f0
    AutoVariableString toString() const;
};

} // namespace GameCore::Player
