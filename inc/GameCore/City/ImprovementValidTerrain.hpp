#pragma once

#include "Libraries.hpp"

class AutoVariableString;

#include "GameCore/ImprovementTypes.hpp"
#include "GameCore/TerrainTypes.hpp"

namespace GameCore::City {

struct ImprovementValidTerrain {
    GameCore::TerrainTypes m_eTerrainType;
    GameCore::ImprovementTypes m_eImprovementType;
    // XP2 declaration 0x289ce80
    AutoVariableString toString() const;
};

} // namespace GameCore::City
