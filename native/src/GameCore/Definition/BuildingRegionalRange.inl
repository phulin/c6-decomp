#pragma once

#include "GameCore/Definition/Building.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21d5380
inline int32 Building::GetRegionalRange() const {
    return m_RegionalRange;
}

} // namespace GameCore::Definition
