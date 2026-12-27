#pragma once

#include "Libraries.hpp"

#include "Types/LinearAlloc/Default.hpp"
#include "Types/Vector.hpp"

namespace GameCore::AI {

using InfluenceVector = ::Types::Vector<short, ::Types::LinearAlloc::Default<1, 0> >;

} // namespace GameCore::AI
