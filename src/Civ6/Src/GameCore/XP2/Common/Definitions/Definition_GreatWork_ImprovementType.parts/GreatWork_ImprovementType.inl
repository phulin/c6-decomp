#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWork_ImprovementType.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x264cd90
inline uint32 GreatWork_ImprovementType::GetResourceTypeHash() const {
    return m_ResourceTypeHash;
}

} // namespace GameCore::Definition
