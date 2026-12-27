#pragma once

#include "Libraries.hpp"

namespace GameCore::Player { class Instance; }

#include "GameCore/TeamTypes.hpp"

namespace GameCore::Player {

using TeamMap = eastl::hash_map<GameCore::TeamTypes, eastl::fixed_vector<GameCore::Player::Instance *, 64, true, eastl::allocator>, eastl::hash<GameCore::TeamTypes>, eastl::equal_to<GameCore::TeamTypes>, eastl::allocator, false>;

} // namespace GameCore::Player
