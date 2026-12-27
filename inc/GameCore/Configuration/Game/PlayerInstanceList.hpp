#pragma once

#include "Libraries.hpp"

#include "GameCore/Configuration/Player/Instance.hpp"

namespace GameCore::Configuration::Game {

using PlayerInstanceList = eastl::fixed_vector<GameCore::Configuration::Player::Instance, 64, true, eastl::allocator>;

} // namespace GameCore::Configuration::Game
