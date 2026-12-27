#pragma once

#include "Libraries.hpp"

namespace GameCore::Diplomacy::Deal::Item { class Instance; }

namespace GameCore::Diplomacy::Deal {

using ConstItemPtrArray = eastl::vector<const GameCore::Diplomacy::Deal::Item::Instance *, eastl::allocator>;

} // namespace GameCore::Diplomacy::Deal
