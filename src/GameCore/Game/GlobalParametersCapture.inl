#pragma once

#include "GameCore/Game/GlobalParameters.hpp"

namespace GameCore::Game {

// Linux XP2 RVA 0x28bcf10
inline int GlobalParameters::CITY_CAPTURED_DAMAGE_PERCENTAGE() const {
    return m_CITY_CAPTURED_DAMAGE_PERCENTAGE;
}

} // namespace GameCore::Game
