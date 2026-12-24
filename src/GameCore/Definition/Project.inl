#pragma once

#include "GameCore/Definition/Project.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x1fe2770
inline uint32 Project::GetCollectionIndex() const {
    return m_CollectionIndex;
}

} // namespace GameCore::Definition
