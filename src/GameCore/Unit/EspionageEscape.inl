#pragma once

#include "GameCore/Unit/Espionage.hpp"

namespace GameCore::Unit {

// Linux XP2 RVA 0x2704940
inline bool Espionage::IsEscapingSpy() const {
    return m_bEscaping;
}

} // namespace GameCore::Unit
