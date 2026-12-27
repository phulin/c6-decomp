#pragma once

#include "Libraries.hpp"

#include "Types/LinearAlloc/Default.hpp"
#include "Types/Vector.hpp"

namespace GameCore::AI {

using AvailableUnitsVector = ::Types::Vector<long long, ::Types::LinearAlloc::Default<1, 0> >;

} // namespace GameCore::AI
