#pragma once

#include "Libraries.hpp"

namespace GameCore::Player { struct ChopFeatureBehavior; }

namespace GameCore::Player {

using ChopFeatureBehaviorList = eastl::vector<GameCore::Player::ChopFeatureBehavior, eastl::allocator>;

} // namespace GameCore::Player
