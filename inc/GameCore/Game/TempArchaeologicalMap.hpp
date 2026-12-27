#pragma once

#include "Libraries.hpp"

namespace GameCore::Game { class TempArchaeologicalRecord; }

namespace GameCore::Game {

using TempArchaeologicalMap = eastl::map<int, GameCore::Game::TempArchaeologicalRecord, eastl::less<int>, eastl::allocator>;

} // namespace GameCore::Game
