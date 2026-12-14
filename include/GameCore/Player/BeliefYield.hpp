#pragma once

#include "c6/auto_variable_string.hpp"
#include "xp2/types.hpp"

namespace GameCore::Player {

class BeliefYield {
public:
    // XP2 declaration 0x2b62500
    BeliefYield();
    // XP2 declaration 0x2b627f0
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
private:
    GameCore::BeliefYieldTypes m_eBeliefYield;  // 0x0
    GameCore::YieldTypes m_eYield;  // 0x4
    int m_iAmount;  // 0x8
    int m_iPerXItems;  // 0xc
    GameCore::DistrictTypes m_eDistrict;  // 0x10
};

} // namespace GameCore::Player
