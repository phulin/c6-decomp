#pragma once

#include "AutoVariableString.hpp"
#include "XP2/Types.hpp"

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
