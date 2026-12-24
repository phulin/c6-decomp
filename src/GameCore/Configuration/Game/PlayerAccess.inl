#pragma once

#include "GameCore/Configuration/Game/Instance.hpp"

// Linux XP2 RVA 0x263d830
inline GameCore::Configuration::Game::PlayerInstanceList&
GameCore::Configuration::Game::Instance::EditPlayers() {
    return m_aPlayerConfigurations;
}
