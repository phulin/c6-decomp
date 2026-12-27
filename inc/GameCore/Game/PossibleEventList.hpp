#pragma once

#include "Libraries.hpp"

namespace GameCore::Game { struct PossibleEvent; }

namespace GameCore::Game {

using PossibleEventList = eastl::vector<GameCore::Game::PossibleEvent, eastl::allocator>;

} // namespace GameCore::Game
