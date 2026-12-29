#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernmentSlot.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2036810
inline uint32 GovernmentSlot::GetCollectionIndex() const {
    return m_CollectionIndex;
}

} // namespace GameCore::Definition
