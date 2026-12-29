#pragma once

#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_StartRegion.h"

namespace GameCore::Map::StartRegion {

// Linux XP2 RVA 0x2ccd6e0
inline const GameCore::Map::Area::Boundaries & Instance::GetBoundaries() const {
    return m_Boundaries;
}

// Linux XP2 RVA 0x2d13150
inline bool Instance::WasChoppedNorthEdge() const {
    return m_bChoppedNorth;
}

// Linux XP2 RVA 0x2d13160
inline bool Instance::WasChoppedSouthEdge() const {
    return m_bChoppedSouth;
}

// Linux XP2 RVA 0x2d13170
inline bool Instance::WasChoppedEastEdge() const {
    return m_bChoppedEast;
}

// Linux XP2 RVA 0x2d13180
inline bool Instance::WasChoppedWestEdge() const {
    return m_bChoppedWest;
}

// Linux XP2 RVA 0x2d12f00
inline void Instance::SetNumDivisions(int iNewValue) {
    m_iNumDivisions = iNewValue;
}

// Linux XP2 RVA 0x2d13020
inline void Instance::SetLandmassID(int iID) {
    m_iLandmassID = iID;
}

} // namespace GameCore::Map::StartRegion
