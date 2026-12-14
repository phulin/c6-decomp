#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::City {

class ImprovementValidTerrain {
public:
    // XP2 declaration 0x289ce80
    // DWARF: AutoVariableString toString() const;
    xp2::Type<"AutoVariableString"> toString() const;
private:
    GameCore::TerrainTypes m_eTerrainType;  // 0x0
    GameCore::ImprovementTypes m_eImprovementType;  // 0x4
};

} // namespace xp2::GameCore::City
