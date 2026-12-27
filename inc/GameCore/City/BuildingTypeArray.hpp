#pragma once

#include "Libraries.hpp"

#include "GameCore/BuildingTypes.hpp"
#include "Types/LinearAlloc/Default.hpp"
#include "Types/Vector.hpp"

namespace GameCore::City {

using BuildingTypeArray = ::Types::Vector<GameCore::BuildingTypes, ::Types::LinearAlloc::Default<1, 0> >;

} // namespace GameCore::City
