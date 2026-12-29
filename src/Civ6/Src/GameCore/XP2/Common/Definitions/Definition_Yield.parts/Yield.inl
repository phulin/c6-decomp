#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x1fe51e0
inline uint32 Yield::GetCollectionIndex() const {
    return m_CollectionIndex;
}

// Linux XP2 RVA 0x24295a0
inline uint32 Yield::GetYieldTypeHash() const {
    return m_YieldTypeHash;
}

} // namespace GameCore::Definition
