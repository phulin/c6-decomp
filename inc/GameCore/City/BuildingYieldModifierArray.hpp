#pragma once

#include "Libraries.hpp"

namespace GameCore::City { struct BuildingYieldModifier; }

#include "Types/LinearAlloc/Default.hpp"
#include "Types/Vector.hpp"

namespace GameCore::City {

using BuildingYieldModifierArray = ::Types::Vector<GameCore::City::BuildingYieldModifier, ::Types::LinearAlloc::Default<1, 0> >;

} // namespace GameCore::City
