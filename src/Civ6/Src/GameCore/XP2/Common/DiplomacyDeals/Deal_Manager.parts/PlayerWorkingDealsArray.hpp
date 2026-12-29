#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Diplomacy::Deal { struct PlayerWorkingDeals; }

namespace GameCore::Diplomacy::Deal {

using PlayerWorkingDealsArray = eastl::vector<GameCore::Diplomacy::Deal::PlayerWorkingDeals, eastl::allocator>;

} // namespace GameCore::Diplomacy::Deal
