#pragma once

#include "GameCore/Definition/GovernmentSlot.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2036810
inline uint32 GovernmentSlot::GetCollectionIndex() const {
    return m_CollectionIndex;
}

} // namespace GameCore::Definition
