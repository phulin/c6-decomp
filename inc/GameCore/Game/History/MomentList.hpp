#pragma once

#include "Libraries.hpp"

namespace GameCore::Game::History { class Moment; }

namespace GameCore::Game::History {

using MomentList = eastl::vector<GameCore::Game::History::Moment, eastl::allocator>;

} // namespace GameCore::Game::History
