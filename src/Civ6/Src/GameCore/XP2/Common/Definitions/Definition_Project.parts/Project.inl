#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x1fe2770
inline uint32 Project::GetCollectionIndex() const {
    return m_CollectionIndex;
}

} // namespace GameCore::Definition
