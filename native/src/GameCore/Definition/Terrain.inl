#pragma once

#include "GameCore/Definition/Terrain.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x20e3240
inline uint32 Terrain::GetCollectionIndex() const {
    return m_CollectionIndex;
}

} // namespace GameCore::Definition
