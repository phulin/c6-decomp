#pragma once

#include "GameCore/Configuration/Game/Instance.hpp"

namespace GameCore::Configuration::Game {

// Linux XP2 RVA 0x29fbd20
inline GameCore::Configuration::Player::Instance& Instance::EditPlayerConfiguration(uint playerIndex) {
    return m_aPlayerConfigurations[playerIndex];
}

} // namespace GameCore::Configuration::Game
