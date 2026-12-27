#pragma once

#include "Libraries.hpp"

namespace GameCore::AI { struct DealItemEval; }

#include "Types/LinearAlloc/Default.hpp"
#include "Types/Vector.hpp"

namespace GameCore::AI {

using DealItemList = ::Types::Vector<GameCore::AI::DealItemEval, ::Types::LinearAlloc::Default<1, 0> >;

} // namespace GameCore::AI
