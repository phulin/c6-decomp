#pragma once

#include "Libraries.hpp"

namespace GameCore::City { class GreatWorkBuilding; }

#include "Types/LinearAlloc/Default.hpp"
#include "Types/Vector.hpp"

namespace GameCore::City {

using GreatWorkBuildingArray = ::Types::Vector<GameCore::City::GreatWorkBuilding, ::Types::LinearAlloc::Default<1, 0> >;

} // namespace GameCore::City
