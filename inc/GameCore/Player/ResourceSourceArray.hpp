#pragma once

#include "Libraries.hpp"

namespace GameCore::Player { struct ResourceSource; }

#include "Types/LinearAlloc/Default.hpp"
#include "Types/Vector.hpp"

namespace GameCore::Player {

using ResourceSourceArray = ::Types::Vector<GameCore::Player::ResourceSource, ::Types::LinearAlloc::Default<1, 0> >;

} // namespace GameCore::Player
