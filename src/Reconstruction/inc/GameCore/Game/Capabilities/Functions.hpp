#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Game::Capabilities { class Manager; }

namespace GameCore::Game::Capabilities {

// XP2 declaration 0x2965910
const GameCore::Game::Capabilities::Manager & Get();
// XP2 declaration 0x2965920
const GameCore::Game::Capabilities::Manager & GetInstance();
// XP2 declaration 0x2965930
bool HasInstance();

} // namespace GameCore::Game::Capabilities
