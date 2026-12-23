#pragma once

#include "GameCore/Definition/Unit.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x1fcccb0
inline uint32 Unit::GetCollectionIndex() const {
    return m_CollectionIndex;
}

} // namespace GameCore::Definition
