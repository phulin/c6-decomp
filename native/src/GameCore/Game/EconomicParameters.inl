#pragma once

#include "GameCore/Game/GlobalParameters.hpp"

namespace GameCore::Game {

// Linux XP2 RVA 0x264cac0
inline int GlobalParameters::INDUSTRY_NUM_REQUIRED_RESOURCES() const {
    return m_INDUSTRY_NUM_REQUIRED_RESOURCES;
}

// Linux XP2 RVA 0x264caf0
inline int GlobalParameters::CORPORATION_NUM_REQUIRED_RESOURCES() const {
    return m_CORPORATION_NUM_REQUIRED_RESOURCES;
}

} // namespace GameCore::Game
