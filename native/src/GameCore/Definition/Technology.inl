#pragma once

#include "GameCore/Definition/Technology.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x1fccd30
inline uint32 Technology::GetCollectionIndex() const {
    return m_CollectionIndex;
}

// Linux XP2 RVA 0x20165d0
inline uint32 Technology::GetTypeHash() const {
    return m_TechnologyTypeHash;
}

} // namespace GameCore::Definition
