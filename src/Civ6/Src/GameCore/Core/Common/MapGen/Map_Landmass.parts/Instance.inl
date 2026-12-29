#pragma once

#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Landmass.h"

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
