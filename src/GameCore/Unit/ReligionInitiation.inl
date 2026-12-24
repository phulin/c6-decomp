#pragma once

#include "GameCore/Unit/Religion.hpp"

namespace GameCore::Unit {

// Linux XP2 RVA 0x2ce63d0
inline int Religion::GetInitiationAmount() const {
    return m_iInitiationAmount;
}

} // namespace GameCore::Unit
