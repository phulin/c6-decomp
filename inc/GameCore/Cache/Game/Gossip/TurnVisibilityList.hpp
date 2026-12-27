#pragma once

#include "Libraries.hpp"

namespace GameCore::Game::Gossip { class TurnVisibility; }

namespace GameCore::Cache::Game::Gossip {

using TurnVisibilityList = eastl::list<std::shared_ptr<GameCore::Game::Gossip::TurnVisibility>, eastl::allocator>;

} // namespace GameCore::Cache::Game::Gossip
