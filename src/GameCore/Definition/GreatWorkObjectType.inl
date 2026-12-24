#pragma once

#include "GameCore/Definition/GreatWorkObjectType.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x203b950
inline uint32 GreatWorkObjectType::GetCollectionIndex() const {
    return m_CollectionIndex;
}

} // namespace GameCore::Definition
