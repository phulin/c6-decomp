#pragma once

#include "Libraries.hpp"

#include "GameCore/GreatWorkListIndex.hpp"
#include "Types/LinearAlloc/Default.hpp"
#include "Types/Vector.hpp"

namespace GameCore::City {

using GreatWorkListIndexArray = ::Types::Vector<GameCore::GreatWorkListIndex, ::Types::LinearAlloc::Default<1, 0> >;

} // namespace GameCore::City
