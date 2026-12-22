#pragma once

#include "GameCore/Definition/Resolution.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x203c6b0
inline uint32 Resolution::GetCollectionIndex() const {
    return m_CollectionIndex;
}

} // namespace GameCore::Definition
