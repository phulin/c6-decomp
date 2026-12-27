#pragma once

#include "Libraries.hpp"

namespace GameCore::City { struct CityIdentityPressure; }

namespace GameCore::City {

using CityIdentityPressureList = eastl::vector<GameCore::City::CityIdentityPressure, eastl::allocator>;

} // namespace GameCore::City
