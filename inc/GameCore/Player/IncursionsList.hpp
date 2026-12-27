#pragma once

#include "Libraries.hpp"

namespace GameCore::Player { struct IncursionData; }

#include "Types/LinearAlloc/Default.hpp"
#include "Types/Vector.hpp"

namespace GameCore::Player {

using IncursionsList = ::Types::Vector<GameCore::Player::IncursionData, ::Types::LinearAlloc::Default<1, 0> >;

} // namespace GameCore::Player
