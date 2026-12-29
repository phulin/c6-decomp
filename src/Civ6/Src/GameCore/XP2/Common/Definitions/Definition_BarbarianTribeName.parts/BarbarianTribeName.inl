#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BarbarianTribeName.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x26b3290
inline const BarbarianTribe * BarbarianTribeName::GetTribeTypeReference() const { return m_TribeTypeReference; }

// Linux XP2 RVA 0x282a3b0
inline uint32 BarbarianTribeName::GetCollectionIndex() const {
    return m_CollectionIndex;
}

} // namespace GameCore::Definition
