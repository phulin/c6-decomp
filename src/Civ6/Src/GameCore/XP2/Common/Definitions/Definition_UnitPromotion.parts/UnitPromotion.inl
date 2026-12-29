#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitPromotion.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x20b44c0
inline uint32 UnitPromotion::GetCollectionIndex() const {
    return m_CollectionIndex;
}

// Linux XP2 RVA 0x2bab250
inline uint32 UnitPromotion::GetPromotionClassHash() const {
    return m_PromotionClassHash;
}

} // namespace GameCore::Definition
