#pragma once

#include "Libraries.hpp"

namespace GameCore::Cache::Trade { struct MovementNode; }

#include "Types/LinearAlloc/Default.hpp"
#include "Types/Vector.hpp"

namespace GameCore::Cache::Trade {

using MovementNodeArray = ::Types::Vector<GameCore::Cache::Trade::MovementNode, ::Types::LinearAlloc::Default<1, 0> >;

} // namespace GameCore::Cache::Trade
