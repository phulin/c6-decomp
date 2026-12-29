#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x1fccdd0
inline uint32 Civic::GetCollectionIndex() const {
    return m_CollectionIndex;
}

// Linux XP2 RVA 0x20172a0
inline uint32 Civic::GetTypeHash() const {
    return m_CivicTypeHash;
}

} // namespace GameCore::Definition
