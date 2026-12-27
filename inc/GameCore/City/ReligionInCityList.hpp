#pragma once

#include "Libraries.hpp"

#include "GameCore/City/ReligionInCity.hpp"
#include "Types/LinearAlloc/DefaultInline.hpp"
#include "Types/Vector.hpp"

namespace GameCore::City {

using ReligionInCityList = ::Types::Vector<GameCore::City::ReligionInCity, ::Types::LinearAlloc::DefaultInline<GameCore::City::ReligionInCity, 7, 51, 0> >;

} // namespace GameCore::City
