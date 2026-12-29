#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.h"

namespace GameCore::Unit {

// Linux XP2 RVA 0x2ce63d0
inline int Religion::GetInitiationAmount() const {
    return m_iInitiationAmount;
}

} // namespace GameCore::Unit
