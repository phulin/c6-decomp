#pragma once

#include "Libraries.hpp"

namespace GameCore::Diplomacy::Deal { class Instance; }

namespace GameCore::Diplomacy::Deal {

using DealArray = eastl::vector<GameCore::Diplomacy::Deal::Instance *, eastl::allocator>;

} // namespace GameCore::Diplomacy::Deal
