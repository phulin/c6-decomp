#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.h"

namespace GameCore::Unit {

// Linux XP2 RVA 0x213cfd0
inline int Religion::GetReligiousHealCharges() const {
    return m_iReligiousHealCharges;
}

} // namespace GameCore::Unit
