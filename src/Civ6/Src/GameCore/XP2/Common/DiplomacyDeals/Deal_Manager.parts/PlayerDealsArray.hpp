#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Diplomacy::Deal { struct PlayerDeals; }

namespace GameCore::Diplomacy::Deal {

using PlayerDealsArray = eastl::vector<GameCore::Diplomacy::Deal::PlayerDeals, eastl::allocator>;

} // namespace GameCore::Diplomacy::Deal
