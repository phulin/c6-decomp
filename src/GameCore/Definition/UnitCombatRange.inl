#pragma once

#include "GameCore/Definition/Unit.hpp"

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
