#pragma once

#include "GameCore/Player/Cities.hpp"

namespace GameCore::Player {

// Linux XP2 RVA 0x20039a0
inline const Cities::CityList & Cities::GetList() const {
    return m_kCities;
}

// Linux XP2 RVA 0x2425490
inline uint Cities::GetPeakCities() const { return m_uiPeakCities; }

} // namespace GameCore::Player
