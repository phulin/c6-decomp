#pragma once

#include "GameCore/Definition/GreatPersonClass.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x20a1080
inline uint32 GreatPersonClass::GetCollectionIndex() const {
    return m_CollectionIndex;
}

} // namespace GameCore::Definition
