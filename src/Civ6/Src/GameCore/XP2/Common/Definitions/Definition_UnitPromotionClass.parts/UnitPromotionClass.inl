#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitPromotionClass.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x20a1160
inline uint32 UnitPromotionClass::GetCollectionIndex() const {
    return m_CollectionIndex;
}

} // namespace GameCore::Definition
