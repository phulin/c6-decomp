#pragma once

#include "Libraries.hpp"

#include "GameCore/CoastalLowlandTypes.hpp"
#include "GameCore/Map/Reflection/RiverInfo1.hpp"
#include "GameCore/TerrainTypes.hpp"

namespace GameCore::Map::Reflection {

struct CoastalLowLand1 {
    GameCore::CoastalLowlandTypes m_eLowland;
    int m_iPlotIndex;
    GameCore::TerrainTypes m_eStartingTerrain;
    GameCore::Map::Reflection::RiverInfo1 m_kStartingRiverInfo;
    bool m_bFlooded;
    bool m_bSubmerged;
    bool m_bProtected;
};

} // namespace GameCore::Map::Reflection
