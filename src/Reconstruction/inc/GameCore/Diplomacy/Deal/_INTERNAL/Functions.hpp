#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Diplomacy::Deal { class Instance; }

namespace GameCore::Diplomacy::Deal::_INTERNAL {

// XP2 declaration 0x2c73b10
eastl::vector<std::unique_ptr<GameCore::Diplomacy::Deal::Instance, std::default_delete<GameCore::Diplomacy::Deal::Instance> >, eastl::allocator>::iterator RemoveDeal(GameCore::Diplomacy::Deal::Instance * pkDeal);
// XP2 declaration 0x2c73af0
eastl::vector<std::unique_ptr<GameCore::Diplomacy::Deal::Instance, std::default_delete<GameCore::Diplomacy::Deal::Instance> >, eastl::allocator>::iterator RemoveDeal(eastl::vector<std::unique_ptr<GameCore::Diplomacy::Deal::Instance, std::default_delete<GameCore::Diplomacy::Deal::Instance> >, eastl::allocator>::iterator itr);
// XP2 declaration 0x2c73a50
void RemoveDealFromPlayers(GameCore::Diplomacy::Deal::Instance * pkDeal);

} // namespace GameCore::Diplomacy::Deal::_INTERNAL
