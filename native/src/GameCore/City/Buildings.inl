#pragma once

#include "GameCore/City/Buildings.hpp"

namespace GameCore::City {

// Linux XP2 RVA 0x2002b20
inline const GameCore::City::GreatWorkBuildingArray & Buildings::GetGreatWorkBuildings() const { return m_aGreatWorkBuildings; }

} // namespace GameCore::City
