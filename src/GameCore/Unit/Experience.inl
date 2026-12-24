#pragma once

#include "GameCore/Unit/Experience.hpp"

namespace GameCore::Unit {

// Linux XP2 RVA 0x26b0c40
inline void Experience::ResetCanPromote(bool bPromote) {
    m_bCanPromote = bPromote;
    m_bExperienceLocked = bPromote;
}

} // namespace GameCore::Unit
