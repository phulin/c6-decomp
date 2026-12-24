#pragma once

#include "GameCore/Definition/BarbarianTribeName.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x26b3290
inline const BarbarianTribe * BarbarianTribeName::GetTribeTypeReference() const { return m_TribeTypeReference; }

// Linux XP2 RVA 0x282a3b0
inline uint32 BarbarianTribeName::GetCollectionIndex() const {
    return m_CollectionIndex;
}

} // namespace GameCore::Definition
