#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.h"

// Linux XP2 RVA 0x263d830
inline GameCore::Configuration::Game::PlayerInstanceList&
GameCore::Configuration::Game::Instance::EditPlayers() {
    return m_aPlayerConfigurations;
}
