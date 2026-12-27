#pragma once

#include "Libraries.hpp"

namespace GameCore::Player { struct GreatPersonEarnedBoost; }

namespace GameCore::Player {

using GreatPersonEarnedBoostList = eastl::vector<GameCore::Player::GreatPersonEarnedBoost, eastl::allocator>;

} // namespace GameCore::Player
