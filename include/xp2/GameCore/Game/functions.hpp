#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Game {

// XP2 declaration 0x2660650
GameCore::Game::Instance & GetInstance();
// XP2 declaration 0x29f8e50
const char * GetSlotTypeName(GameCore::SlotStatus eStatus);
} // namespace xp2::GameCore::Game
