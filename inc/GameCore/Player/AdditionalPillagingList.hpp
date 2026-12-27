#pragma once

#include "Libraries.hpp"

namespace GameCore::Player { struct AdditionalPillaging; }

namespace GameCore::Player {

using AdditionalPillagingList = eastl::vector<GameCore::Player::AdditionalPillaging, eastl::allocator>;

} // namespace GameCore::Player
