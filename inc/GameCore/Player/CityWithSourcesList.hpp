#pragma once

#include "Libraries.hpp"

namespace GameCore::Player { struct CityWithSources; }

namespace GameCore::Player {

using CityWithSourcesList = eastl::vector<GameCore::Player::CityWithSources, eastl::allocator>;

} // namespace GameCore::Player
