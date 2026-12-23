#pragma once

#include "GameCore/Definition/BarbarianTribe.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2829580
inline int32 BarbarianTribe::GetCityAttackBoldness() const {
    return m_CityAttackBoldness;
}

// Linux XP2 RVA 0x2829600
inline int32 BarbarianTribe::GetRaidingBoldness() const {
    return m_RaidingBoldness;
}

} // namespace GameCore::Definition
