#pragma once

#include "XP2/Types.hpp"

namespace GameCore::Game {

GameCore::Game::Instance & GetInstance();
const char * GetSlotTypeName(GameCore::SlotStatus eStatus);
} // namespace GameCore::Game
