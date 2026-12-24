#pragma once

#include "GameCore/Definition/GreatWork.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x264cd10
inline uint32 GreatWork::GetCollectionIndex() const {
    return m_CollectionIndex;
}

} // namespace GameCore::Definition
