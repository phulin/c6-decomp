#pragma once

#include "Libraries.hpp"

namespace GameCore::Cache::Player { class Instance; }

namespace GameCore::Cache::Player {

using List = eastl::fixed_vector<GameCore::Cache::Player::Instance *, 64, true, eastl::allocator>;

} // namespace GameCore::Cache::Player
