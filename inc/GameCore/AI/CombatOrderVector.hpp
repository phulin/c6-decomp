#pragma once

#include "Libraries.hpp"

namespace GameCore::AI { struct CombatOrders; }

#include "Types/LinearAlloc/Default.hpp"
#include "Types/Vector.hpp"

namespace GameCore::AI {

using CombatOrderVector = ::Types::Vector<GameCore::AI::CombatOrders, ::Types::LinearAlloc::Default<1, 0> >;

} // namespace GameCore::AI
