#pragma once

#include "Libraries.hpp"

namespace GameCore::Map::Player::Visibility { struct PlayerTypeCount; }

#include "Types/LinearAlloc/Default.hpp"
#include "Types/Vector.hpp"

namespace GameCore::Map::Player::Visibility {

using SharedVisibilityPlayerCount = ::Types::Vector<GameCore::Map::Player::Visibility::PlayerTypeCount, ::Types::LinearAlloc::Default<1, 0> >;

} // namespace GameCore::Map::Player::Visibility
