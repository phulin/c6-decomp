#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Religion.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x217a4e0
inline bool Religion::IsRequiresCustomName() const {
    return m_RequiresCustomName;
}

// Linux XP2 RVA 0x217a490
inline uint32 Religion::GetCollectionIndex() const {
    return m_CollectionIndex;
}

} // namespace GameCore::Definition
