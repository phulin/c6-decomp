#pragma once

#include "Libraries.hpp"

#include "Types/LinearAlloc/Default.hpp"
#include "Types/Vector.hpp"

namespace GameCore::Map::Player::Visibility {

using RevealedStateArray = ::Types::Vector<bool, ::Types::LinearAlloc::Default<1, 0> >;

} // namespace GameCore::Map::Player::Visibility
