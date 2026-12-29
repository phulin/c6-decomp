#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Diplomacy::Deal { struct WorkingDeal; }

namespace GameCore::Diplomacy::Deal {

using WorkingDealArray = eastl::vector<GameCore::Diplomacy::Deal::WorkingDeal, eastl::allocator>;

} // namespace GameCore::Diplomacy::Deal
