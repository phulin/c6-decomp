#pragma once

#include "Libraries.hpp"

namespace GameCore::Cache::Game::Gossip { struct VisibleOccurrencEntry; }

namespace GameCore::Cache::Game::Gossip {

using VisibleOccurrencList = eastl::list<GameCore::Cache::Game::Gossip::VisibleOccurrencEntry, eastl::allocator>;

} // namespace GameCore::Cache::Game::Gossip
