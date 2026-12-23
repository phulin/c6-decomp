#pragma once

#include "GameCore/Definition/Feature.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2194af0
inline bool Feature::IsNaturalWonder() const {
    return m_NaturalWonder;
}

// Linux XP2 RVA 0x1fe8250
inline uint32 Feature::GetCollectionIndex() const {
    return m_CollectionIndex;
}

} // namespace GameCore::Definition
