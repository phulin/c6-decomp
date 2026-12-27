#pragma once

#include "Libraries.hpp"

#include "GameCore/PlayerTypes.hpp"

namespace GameCore::Player {

using IDList = eastl::fixed_vector<GameCore::PlayerTypes, 65, true, eastl::allocator>;

} // namespace GameCore::Player
