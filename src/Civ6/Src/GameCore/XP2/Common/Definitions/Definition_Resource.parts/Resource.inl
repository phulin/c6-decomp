#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x1fcd1c0
inline uint32 Resource::GetCollectionIndex() const {
    return m_CollectionIndex;
}

// Linux XP2 RVA 0x20a0de0
inline uint32 Resource::GetResourceClassTypeHash() const {
    return m_ResourceClassTypeHash;
}

// Linux XP2 RVA 0x1fe7d70
inline uint32 Resource::GetTypeHash() const {
    return m_ResourceTypeHash;
}

// Linux XP2 RVA 0x20dfa00
inline uint32 Resource::GetResourceTypeHash() const {
    return m_ResourceTypeHash;
}

} // namespace GameCore::Definition
