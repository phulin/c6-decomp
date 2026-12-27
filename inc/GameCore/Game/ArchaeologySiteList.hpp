#pragma once

#include "Libraries.hpp"

namespace GameCore::Game { class TempVectorRecord; }

namespace GameCore::Game {

using ArchaeologySiteList = eastl::vector<GameCore::Game::TempVectorRecord, eastl::allocator>;

} // namespace GameCore::Game
