#pragma once

#include "c6/auto_variable_string.hpp"
#include "xp2/types.hpp"

namespace GameCore::City {

class ImprovementValidTerrain {
public:
    // XP2 declaration 0x289ce80
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
private:
    GameCore::TerrainTypes m_eTerrainType;  // 0x0
    GameCore::ImprovementTypes m_eImprovementType;  // 0x4
};

} // namespace GameCore::City
