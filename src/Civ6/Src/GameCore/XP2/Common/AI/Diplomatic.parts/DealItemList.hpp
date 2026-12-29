#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::AI { struct DealItemEval; }

#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_Vector.h"

namespace GameCore::AI {

using DealItemList = ::Types::Vector<GameCore::AI::DealItemEval, ::Types::LinearAlloc::Default<1, 0> >;

} // namespace GameCore::AI
