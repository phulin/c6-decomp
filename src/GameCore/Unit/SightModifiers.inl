#pragma once

#include "GameCore/Unit/SightModifiers.hpp"

namespace GameCore::Unit {

// Linux XP2 RVA 0x20e1c00
inline int SightModifiers::GetSightRange() const {
    return m_iSightRange;
}

} // namespace GameCore::Unit
