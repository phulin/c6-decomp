#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernorPromotion.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2119360
inline uint32 GovernorPromotion::GetCollectionIndex() const {
    return m_CollectionIndex;
}

} // namespace GameCore::Definition
