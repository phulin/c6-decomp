#pragma once

#include "Libraries.hpp"

namespace GameCore::Game::Climate { class CarbonSequestered; }

namespace GameCore::Game::Climate {

using CarbonSequesteredList = eastl::vector<GameCore::Game::Climate::CarbonSequestered, eastl::allocator>;

} // namespace GameCore::Game::Climate
