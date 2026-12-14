#pragma once

#include "c6/auto_variable_string.hpp"
#include "xp2/types.hpp"

namespace GameCore::City {

class BuildingYieldModifier {
public:
    // XP2 declaration 0x2863320
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
private:
    GameCore::BuildingTypes m_eBuilding;  // 0x0
    GameCore::YieldTypes m_eYield;  // 0x4
    int m_iModifier;  // 0x8
};

} // namespace GameCore::City
