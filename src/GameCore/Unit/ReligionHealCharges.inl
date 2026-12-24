#pragma once

#include "GameCore/Unit/Religion.hpp"

namespace GameCore::Unit {

// Linux XP2 RVA 0x213cfd0
inline int Religion::GetReligiousHealCharges() const {
    return m_iReligiousHealCharges;
}

} // namespace GameCore::Unit
