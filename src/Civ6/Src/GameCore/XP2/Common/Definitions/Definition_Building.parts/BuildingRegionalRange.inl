#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21d5380
inline int32 Building::GetRegionalRange() const {
    return m_RegionalRange;
}

} // namespace GameCore::Definition
