#pragma once

#include "GameCore/Definition/PseudoYield.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x1fe4ca0
inline uint32 PseudoYield::GetCollectionIndex() const {
    return m_CollectionIndex;
}

} // namespace GameCore::Definition
