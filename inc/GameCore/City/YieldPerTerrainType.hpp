#pragma once

#include "Libraries.hpp"

class AutoVariableString;

#include "FixedPointT.hpp"
#include "GameCore/FixedPoint.hpp"
#include "GameCore/TerrainTypes.hpp"
#include "GameCore/YieldTypes.hpp"

namespace GameCore::City {

struct YieldPerTerrainType {
    GameCore::TerrainTypes m_eTerrainType;
    GameCore::YieldTypes m_eYieldType;
    GameCore::FixedPoint m_xAmount;
    // XP2 declaration 0x289cd50
    AutoVariableString toString() const;
};

} // namespace GameCore::City
