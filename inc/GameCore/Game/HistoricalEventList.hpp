#pragma once

#include "Libraries.hpp"

namespace GameCore::Game { struct HistoricalEvent; }

namespace GameCore::Game {

using HistoricalEventList = eastl::vector<GameCore::Game::HistoricalEvent, eastl::allocator>;

} // namespace GameCore::Game
