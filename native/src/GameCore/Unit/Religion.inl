#pragma once

#include "GameCore/Unit/Religion.hpp"

namespace GameCore::Unit {

// Linux XP2 RVA 0x2ce6350
inline YieldTypes Religion::GetInitiationYield() const {
    return m_eInitiationYield;
}

} // namespace GameCore::Unit
