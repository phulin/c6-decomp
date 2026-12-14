#pragma once

#include "AutoVariableString.hpp"
#include "XP2/Types.hpp"

namespace GameCore::Player {

class ReligionBuildingYieldModifier {
public:
    // XP2 declaration 0x2b62570
    ReligionBuildingYieldModifier();
    // XP2 declaration 0x2b62850
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
private:
    GameCore::YieldTypes m_eYield;  // 0x0
    int m_iMultiplier;  // 0x4
    bool m_bFounderOnly;  // 0x8
};

} // namespace GameCore::Player
