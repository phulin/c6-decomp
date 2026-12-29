#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Configuration::Game { class Instance; }

namespace GameCore::Configuration::Game::Resolver {

// XP2 declaration 0x28e7180
bool CITY_STATE_COUNT(GameCore::Configuration::Game::Instance & kConfig);
// XP2 declaration 0x28e7840
bool FREE_CITIES(GameCore::Configuration::Game::Instance & kConfig);
// XP2 declaration 0x28e6f60
bool NO_BARBARIANS(GameCore::Configuration::Game::Instance & kConfig);
// XP2 declaration 0x28e7460
bool RandomCityStates(GameCore::Configuration::Game::Instance & kConfig);

} // namespace GameCore::Configuration::Game::Resolver
