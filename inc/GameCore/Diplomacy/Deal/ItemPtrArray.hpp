#pragma once

#include "Libraries.hpp"

namespace GameCore::Diplomacy::Deal::Item { class Instance; }

namespace GameCore::Diplomacy::Deal {

using ItemPtrArray = eastl::vector<GameCore::Diplomacy::Deal::Item::Instance *, eastl::allocator>;

} // namespace GameCore::Diplomacy::Deal
