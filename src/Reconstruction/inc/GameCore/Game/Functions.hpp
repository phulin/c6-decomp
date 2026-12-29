#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Game { class Instance; }

namespace GameCore::Game {

// XP2 declaration 0x2660650
GameCore::Game::Instance & GetInstance();
// XP2 declaration 0x2660660
bool IsInstanced();

} // namespace GameCore::Game
