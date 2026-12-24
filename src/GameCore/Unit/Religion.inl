#pragma once

#include "GameCore/Unit/Religion.hpp"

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
