#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_PseudoYield.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x1fe4ca0
inline uint32 PseudoYield::GetCollectionIndex() const {
    return m_CollectionIndex;
}

} // namespace GameCore::Definition
