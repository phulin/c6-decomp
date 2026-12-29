#pragma once

#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Territory.h"

namespace GameCore::Map::Territory {

// Inlined in Container::Add at 0x2d1e5e0.
inline __attribute__((always_inline)) void Instance::SetID(int id) {
    m_iID = id;
}

// Linux XP2 RVA 0x2ccf700
inline GameCore::TerrainClassTypes Instance::GetPrimaryTerrainClass() const {
    return m_ePrimaryTerrainClass;
}

// Linux XP2 RVA 0x2ccf710
inline int Instance::GetPlotCount() const {
    return m_iPlotCount;
}

// Linux XP2 RVA 0x2ccf6f0
inline int Instance::GetID() const {
    return m_iID;
}

} // namespace GameCore::Map::Territory
