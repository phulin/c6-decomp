#pragma once

#include "Libraries.hpp"

namespace GameCore::Diplomacy::Deal { class Instance; }

namespace GameCore::Diplomacy::Deal {

using MasterDealArray = eastl::vector<std::unique_ptr<GameCore::Diplomacy::Deal::Instance, std::default_delete<GameCore::Diplomacy::Deal::Instance> >, eastl::allocator>;

} // namespace GameCore::Diplomacy::Deal
