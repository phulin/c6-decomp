#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BuildingReplace.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2a5be20
inline uint32 BuildingReplace::GetCollectionIndex() const {
    return m_CollectionIndex;
}

} // namespace GameCore::Definition
