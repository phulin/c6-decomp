#pragma once

#include "Libraries.hpp"

namespace GameCore::Player { class Instance; }

namespace GameCore::Player {

using List = eastl::fixed_vector<GameCore::Player::Instance *, 64, true, eastl::allocator>;

} // namespace GameCore::Player
