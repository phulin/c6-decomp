#pragma once

#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"

namespace GameCore::City {

// Linux XP2 RVA 0x2002b20
inline const GameCore::City::GreatWorkBuildingArray & Buildings::GetGreatWorkBuildings() const { return m_aGreatWorkBuildings; }

// Linux XP2 RVA 0x2869290
inline GameCore::City::Instance & Buildings::EditCity() {
    return *m_pCity;
}

// Linux XP2 RVA 0x28692a0
inline const GameCore::City::Instance & Buildings::GetCity() const {
    return *m_pCity;
}

} // namespace GameCore::City
