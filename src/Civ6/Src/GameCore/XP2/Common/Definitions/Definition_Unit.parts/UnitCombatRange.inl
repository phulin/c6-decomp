#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21c1000
inline int32 Unit::GetRange() const {
    return m_Range;
}

// Linux XP2 RVA 0x21c1010
inline int32 Unit::GetAntiAirCombat() const {
    return m_AntiAirCombat;
}

} // namespace GameCore::Definition
