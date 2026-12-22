#pragma once

#include "GameCore/Definition/Technology.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x1fccd30
inline uint32 Technology::GetCollectionIndex() const {
    return m_CollectionIndex;
}

} // namespace GameCore::Definition
