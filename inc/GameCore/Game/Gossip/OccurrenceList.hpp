#pragma once

#include "Libraries.hpp"

namespace GameCore::Game::Gossip { struct Occurrence; }

namespace GameCore::Game::Gossip {

using OccurrenceList = eastl::list<std::shared_ptr<GameCore::Game::Gossip::Occurrence>, eastl::allocator>;

} // namespace GameCore::Game::Gossip
