#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_TerrainClass.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x295bb20
inline uint32 TerrainClass::GetCollectionIndex() const {
    return m_CollectionIndex;
}

} // namespace GameCore::Definition
