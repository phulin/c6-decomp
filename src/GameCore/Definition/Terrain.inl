#pragma once

#include "GameCore/Definition/Terrain.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x20e3240
inline uint32 Terrain::GetCollectionIndex() const {
    return m_CollectionIndex;
}

// Linux XP2 RVA 0x2427270
inline const TerrainClassReferenceCollection & Terrain::GetTerrainClasses() const {
    return m_TerrainClasses;
}

} // namespace GameCore::Definition
