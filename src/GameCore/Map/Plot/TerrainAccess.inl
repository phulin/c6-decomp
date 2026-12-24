#pragma once

#include "GameCore/Map/Plot/Instance.hpp"

// Linux XP2 RVA 0x20e35a0
inline GameCore::TerrainTypes GameCore::Map::Plot::Instance::GetTerrainType() const {
    return static_cast<TerrainTypes>(m_kConstants.m_eTerrainType);
}
