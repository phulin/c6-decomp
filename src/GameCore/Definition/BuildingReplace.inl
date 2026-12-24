#pragma once

#include "GameCore/Definition/BuildingReplace.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2a5be20
inline uint32 BuildingReplace::GetCollectionIndex() const {
    return m_CollectionIndex;
}

} // namespace GameCore::Definition
