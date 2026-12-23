#pragma once

#include "GameCore/Definition/Unit.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x1fcccb0
inline uint32 Unit::GetCollectionIndex() const {
    return m_CollectionIndex;
}

// Linux XP2 RVA 0x1fe4c20
inline int32 Unit::GetCombat() const {
    return m_Combat;
}

// Linux XP2 RVA 0x1fe52c0
inline uint32 Unit::GetTypeHash() const {
    return m_UnitTypeHash;
}

} // namespace GameCore::Definition
