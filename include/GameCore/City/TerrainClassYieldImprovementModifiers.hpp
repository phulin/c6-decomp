#pragma once

#include "c6/auto_variable_string.hpp"
#include "xp2/types.hpp"

namespace GameCore::City {

class TerrainClassYieldImprovementModifiers {
public:
    // XP2 declaration 0x289cee0
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
private:
    GameCore::ImprovementTypes m_eImprovementType;  // 0x0
    GameCore::YieldTypes m_eYieldType;  // 0x4
    int m_iAmount;  // 0x8
};

} // namespace GameCore::City
