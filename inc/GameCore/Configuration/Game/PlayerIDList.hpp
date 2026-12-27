#pragma once

#include "Libraries.hpp"

#include "GameCore/PlayerTypes.hpp"

namespace GameCore::Configuration::Game {

using PlayerIDList = eastl::fixed_vector<GameCore::PlayerTypes, 64, true, eastl::allocator>;

} // namespace GameCore::Configuration::Game
