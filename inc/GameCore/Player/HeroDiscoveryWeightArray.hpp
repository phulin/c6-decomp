#pragma once

#include "Libraries.hpp"

namespace GameCore::Player { class HeroDiscoveryWeightData; }

namespace GameCore::Player {

using HeroDiscoveryWeightArray = eastl::vector<GameCore::Player::HeroDiscoveryWeightData, eastl::allocator>;

} // namespace GameCore::Player
