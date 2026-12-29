#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWorkObjectType.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x203b950
inline uint32 GreatWorkObjectType::GetCollectionIndex() const {
    return m_CollectionIndex;
}

} // namespace GameCore::Definition
