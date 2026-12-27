#pragma once

#include "Libraries.hpp"

namespace GameCore::Diplomacy::Deal { struct PendingDeal; }

namespace GameCore::Diplomacy::Deal {

using PendingDealList = eastl::vector<GameCore::Diplomacy::Deal::PendingDeal, eastl::allocator>;

} // namespace GameCore::Diplomacy::Deal
