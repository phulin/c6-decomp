#pragma once

#include "Libraries.hpp"

namespace GameCore::Game { class ReligionData; }

namespace GameCore::Game {

using ReligionList = eastl::vector<GameCore::Game::ReligionData, eastl::allocator>;

} // namespace GameCore::Game
