#pragma once

#include "Libraries.hpp"

namespace GameCore::Configuration::Player { class Instance; }

namespace GameCore::Configuration::Game {

using PlayerList = eastl::fixed_vector<const GameCore::Configuration::Player::Instance *, 64, true, eastl::allocator>;

} // namespace GameCore::Configuration::Game
