#pragma once

#include "GameCore/Game/GlobalParameters.hpp"

namespace GameCore::Game {

// Linux XP2 RVA 0x20dec00
inline float GlobalParameters::COMBAT_POWER_SCALING() const {
    return m_COMBAT_POWER_SCALING;
}

// Linux XP2 RVA 0x2da8aa0
inline int GlobalParameters::COMBAT_HEAL_RELIGIOUS_CHARGE() const {
    return m_COMBAT_HEAL_RELIGIOUS_CHARGE;
}

} // namespace GameCore::Game
