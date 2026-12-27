#pragma once

#include "Libraries.hpp"

namespace GameCore::Game::Fallout { struct NuclearReactors; }

namespace GameCore::Game::Fallout {

using ReactorList = eastl::vector<GameCore::Game::Fallout::NuclearReactors, eastl::allocator>;

} // namespace GameCore::Game::Fallout
