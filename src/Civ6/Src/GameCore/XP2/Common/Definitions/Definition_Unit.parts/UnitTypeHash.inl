#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x1fe5a70
inline uint32 Unit::GetUnitTypeHash() const {
    return m_UnitTypeHash;
}

} // namespace GameCore::Definition
