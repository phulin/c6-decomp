#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.h"

namespace GameCore::Unit {

// Linux XP2 RVA 0x2ce6350
inline YieldTypes Religion::GetInitiationYield() const {
    return m_eInitiationYield;
}

// Linux XP2 RVA 0x213ce80
inline ReligionTypes Religion::GetReligionType() const {
    return m_eReligionType;
}

// Linux XP2 RVA 0x213ce90
inline int Religion::GetReligiousStrength() const {
    return m_iReligiousStrength;
}

} // namespace GameCore::Unit
