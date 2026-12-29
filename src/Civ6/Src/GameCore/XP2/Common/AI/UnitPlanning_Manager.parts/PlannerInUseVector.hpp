#pragma once

#include "Reconstruction/inc/Libraries.hpp"

#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_Vector.h"

namespace GameCore::AI::Planning {

using PlannerInUseVector = ::Types::Vector<std::int64_t, ::Types::LinearAlloc::Default<1, 0> >;

} // namespace GameCore::AI::Planning
