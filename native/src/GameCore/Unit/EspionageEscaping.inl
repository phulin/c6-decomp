#pragma once

#include "GameCore/Unit/Espionage.hpp"

namespace GameCore::Unit {

// Linux XP2 RVA 0x2bea2a0
inline void Espionage::SetIsEscaping(bool bNewValue) {
    m_bEscaping = bNewValue;
}

} // namespace GameCore::Unit
