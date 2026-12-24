#pragma once

#include "GameCore/Definition/TerrainClass.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x295bb20
inline uint32 TerrainClass::GetCollectionIndex() const {
    return m_CollectionIndex;
}

} // namespace GameCore::Definition
