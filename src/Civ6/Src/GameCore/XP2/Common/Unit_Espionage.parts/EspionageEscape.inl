#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.h"

namespace GameCore::Unit {

// Linux XP2 RVA 0x2704940
inline bool Espionage::IsEscapingSpy() const {
    return m_bEscaping;
}

} // namespace GameCore::Unit
