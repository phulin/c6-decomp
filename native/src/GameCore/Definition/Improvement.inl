#pragma once

#include "GameCore/Definition/Improvement.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x1fccd10
inline uint32 Improvement::GetCollectionIndex() const {
    return m_CollectionIndex;
}

} // namespace GameCore::Definition
