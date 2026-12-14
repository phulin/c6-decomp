#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Player {

class BeliefYield {
public:
    // XP2 declaration 0x2b62500
    BeliefYield();
    // XP2 declaration 0x2b627f0
    // DWARF: AutoVariableString toString() const;
    xp2::Type<"AutoVariableString"> toString() const;
private:
    GameCore::BeliefYieldTypes m_eBeliefYield;  // 0x0
    GameCore::YieldTypes m_eYield;  // 0x4
    int m_iAmount;  // 0x8
    int m_iPerXItems;  // 0xc
    GameCore::DistrictTypes m_eDistrict;  // 0x10
};

} // namespace xp2::GameCore::Player
