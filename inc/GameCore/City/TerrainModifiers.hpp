#pragma once

#include "Libraries.hpp"

class AutoVariableString;

#include "GameCore/ImprovementTypes.hpp"
#include "GameCore/TerrainTypes.hpp"
#include "GameCore/YieldTypes.hpp"

namespace GameCore::City {

struct TerrainModifiers {
    GameCore::TerrainTypes m_eTerrainType;
    GameCore::ImprovementTypes m_eAdjacentImprovementType;
    GameCore::YieldTypes m_eYieldType;
    int iYieldAmount;
    // XP2 declaration 0x289ce20
    AutoVariableString toString() const;
};

} // namespace GameCore::City
