#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Governor.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x20e9f30
inline uint32 Governor::GetCollectionIndex() const {
    return m_CollectionIndex;
}

// Linux XP2 RVA 0x21192f0
inline const GovernorPromotionReferenceCollection & Governor::GetPromotionCollection() const {
    return m_PromotionCollection;
}

} // namespace GameCore::Definition
