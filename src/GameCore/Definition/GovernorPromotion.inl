#pragma once

#include "GameCore/Definition/GovernorPromotion.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2119360
inline uint32 GovernorPromotion::GetCollectionIndex() const {
    return m_CollectionIndex;
}

} // namespace GameCore::Definition
