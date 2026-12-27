#pragma once

#include "Libraries.hpp"

namespace GameCore::AI { struct UnitEfficiencyInfo; }

#include "Types/LinearAlloc/Default.hpp"
#include "Types/Vector.hpp"

namespace GameCore::AI {

using EfficiencyInfoList = ::Types::Vector<GameCore::AI::UnitEfficiencyInfo, ::Types::LinearAlloc::Default<1, 0> >;

} // namespace GameCore::AI
