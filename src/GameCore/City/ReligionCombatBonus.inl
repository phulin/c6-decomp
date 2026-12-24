#pragma once

#include "GameCore/City/Religion.hpp"

namespace GameCore::City {

// Linux XP2 RVA 0x2be22e0
inline int Religion::GetReligiousCombatBonus() const {
    return m_iReligiousCombatBonus;
}

} // namespace GameCore::City
