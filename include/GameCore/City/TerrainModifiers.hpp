#pragma once

#include "c6/auto_variable_string.hpp"
#include "xp2/types.hpp"

namespace GameCore::City {

class TerrainModifiers {
public:
    // XP2 declaration 0x289ce20
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
private:
    GameCore::TerrainTypes m_eTerrainType;  // 0x0
    GameCore::ImprovementTypes m_eAdjacentImprovementType;  // 0x4
    GameCore::YieldTypes m_eYieldType;  // 0x8
    int iYieldAmount;  // 0xc
};

} // namespace GameCore::City
