#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Cache::Game { class Instance; }

namespace GameCore::Cache::Game {

// XP2 declaration 0x2762b70
GameCore::Cache::Game::Instance & EditInstance();
// XP2 declaration 0x2762b60
const GameCore::Cache::Game::Instance & GetInstance();

} // namespace GameCore::Cache::Game
