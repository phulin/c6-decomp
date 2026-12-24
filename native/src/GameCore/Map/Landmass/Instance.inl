#pragma once

#include "GameCore/Map/Landmass/Instance.hpp"

namespace GameCore::Map::Landmass {

// Linux XP2 RVA 0x2907700
inline int Instance::GetPlotCount() const {
    return m_iNumPlots;
}

// Linux XP2 RVA 0x2907710
inline int Instance::GetID() const {
    return m_iID;
}

} // namespace GameCore::Map::Landmass
