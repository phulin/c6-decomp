#pragma once

#include "Libraries.hpp"

namespace GameCore::Player { struct ResourceSourceSummary; }

#include "Types/LinearAlloc/Default.hpp"
#include "Types/Vector.hpp"

namespace GameCore::Player {

using ResourceSourceSummaryArray = ::Types::Vector<GameCore::Player::ResourceSourceSummary, ::Types::LinearAlloc::Default<1, 0> >;

} // namespace GameCore::Player
