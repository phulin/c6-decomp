#pragma once

#include "Libraries.hpp"

#include "GameCore/PlayerTypes.hpp"
#include "Types/LinearAlloc/Default.hpp"
#include "Types/Vector.hpp"

namespace GameCore::Map::Player::Visibility {

using SharedVisibilityPlayerList = ::Types::Vector<GameCore::PlayerTypes, ::Types::LinearAlloc::Default<1, 0> >;

} // namespace GameCore::Map::Player::Visibility
