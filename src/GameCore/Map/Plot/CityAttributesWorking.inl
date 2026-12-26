#pragma once

#include "GameCore/Map/Plot/CityAttributes.hpp"

namespace GameCore::Map {

// Linux XP2 RVA 0x2d67050
inline void Plot::CityAttributes::SetWorkingCity(GameCore::Player::ComponentID::IDType idValue) {
    m_kValues.m_idWorkingCity = idValue;
}

} // namespace GameCore::Map
