#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Player {

class DistrictCreateYield {
public:
    // XP2 declaration 0x2ae4340
    DistrictCreateYield();
    // XP2 declaration 0x2ae4850
    // DWARF: AutoVariableString toString() const;
    xp2::Type<"AutoVariableString"> toString() const;
private:
    GameCore::DistrictTypes m_eDistrict;  // 0x0
    GameCore::YieldTypes m_eYield;  // 0x4
    int m_iAmount;  // 0x8
    bool m_bYieldBasedOnAppeal;  // 0xc
    bool m_bMustReplaceImprovement;  // 0xd
    GameCore::ImprovementTypes m_eImprovement;  // 0x10
};

} // namespace xp2::GameCore::Player
