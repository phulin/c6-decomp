#pragma once

#include "GameCore/Definition/Resource.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x1fcd1c0
inline uint32 Resource::GetCollectionIndex() const {
    return m_CollectionIndex;
}

// Linux XP2 RVA 0x20a0de0
inline uint32 Resource::GetResourceClassTypeHash() const {
    return m_ResourceClassTypeHash;
}

} // namespace GameCore::Definition
