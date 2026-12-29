#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Diplomacy::Deal { struct ItemCreator; }

namespace GameCore::Diplomacy::Deal {

using ItemCreatorArray = eastl::vector<GameCore::Diplomacy::Deal::ItemCreator, eastl::allocator>;

} // namespace GameCore::Diplomacy::Deal
