#pragma once

#include "XP2/Types.hpp"

namespace GameCore::Game {

// XP2 declaration 0x2660650
GameCore::Game::Instance & GetInstance();
// XP2 declaration 0x29f8e50
const char * GetSlotTypeName(GameCore::SlotStatus eStatus);
} // namespace GameCore::Game
