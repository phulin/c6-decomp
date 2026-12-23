#pragma once

#include "GameCore/Definition/District.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x1fcccf0
inline uint32 District::GetCollectionIndex() const {
    return m_CollectionIndex;
}

} // namespace GameCore::Definition
