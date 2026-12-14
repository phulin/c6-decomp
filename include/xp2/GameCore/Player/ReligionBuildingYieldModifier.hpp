#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Player {

class ReligionBuildingYieldModifier {
public:
    // XP2 declaration 0x2b62570
    ReligionBuildingYieldModifier();
    // XP2 declaration 0x2b62850
    // DWARF: AutoVariableString toString() const;
    xp2::Type<"AutoVariableString"> toString() const;
private:
    GameCore::YieldTypes m_eYield;  // 0x0
    int m_iMultiplier;  // 0x4
    bool m_bFounderOnly;  // 0x8
};

} // namespace xp2::GameCore::Player
