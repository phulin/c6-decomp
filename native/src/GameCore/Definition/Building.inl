#pragma once

#include "GameCore/Definition/Building.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x1fccc60
inline uint32 Building::GetCollectionIndex() const {
    return m_CollectionIndex;
}

} // namespace GameCore::Definition
