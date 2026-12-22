#pragma once

#include "GameCore/Definition/UnitPromotion.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x20b44c0
inline uint32 UnitPromotion::GetCollectionIndex() const {
    return m_CollectionIndex;
}

} // namespace GameCore::Definition
