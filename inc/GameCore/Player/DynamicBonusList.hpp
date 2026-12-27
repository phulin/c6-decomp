#pragma once

#include "Libraries.hpp"

namespace GameCore::Player { struct DiploVisibilityAddition; }

namespace GameCore::Player {

using DynamicBonusList = eastl::vector<GameCore::Player::DiploVisibilityAddition, eastl::allocator>;

} // namespace GameCore::Player
