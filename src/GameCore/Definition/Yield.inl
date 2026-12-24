#pragma once

#include "GameCore/Definition/Yield.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x1fe51e0
inline uint32 Yield::GetCollectionIndex() const {
    return m_CollectionIndex;
}

// Linux XP2 RVA 0x24295a0
inline uint32 Yield::GetYieldTypeHash() const {
    return m_YieldTypeHash;
}

} // namespace GameCore::Definition
