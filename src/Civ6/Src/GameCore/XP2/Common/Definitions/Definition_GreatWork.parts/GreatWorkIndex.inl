#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWork.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x264cd10
inline uint32 GreatWork::GetCollectionIndex() const {
    return m_CollectionIndex;
}

} // namespace GameCore::Definition
