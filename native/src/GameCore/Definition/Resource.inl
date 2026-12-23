#pragma once

#include "GameCore/Definition/Resource.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x1fcd1c0
inline uint32 Resource::GetCollectionIndex() const {
    return m_CollectionIndex;
}

} // namespace GameCore::Definition
