#pragma once

#include "GameCore/Definition/GreatWork_ImprovementType.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x264cd90
inline uint32 GreatWork_ImprovementType::GetResourceTypeHash() const {
    return m_ResourceTypeHash;
}

} // namespace GameCore::Definition
