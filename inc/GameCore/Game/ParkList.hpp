#pragma once

#include "Libraries.hpp"

namespace GameCore::Game { class ParkData; }

namespace GameCore::Game {

using ParkList = eastl::vector<GameCore::Game::ParkData, eastl::allocator>;

} // namespace GameCore::Game
