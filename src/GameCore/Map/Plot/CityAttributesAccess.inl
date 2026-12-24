#pragma once

#include "GameCore/Map/Plot/CityAttributes.hpp"

namespace GameCore::Map::Plot {

// Linux XP2 RVA 0x2004120
inline GameCore::PlayerTypes CityAttributes::GetPlayer() const {
    return static_cast<GameCore::PlayerTypes>(m_kValues.m_ePlayer);
}

} // namespace GameCore::Map::Plot
