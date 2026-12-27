#pragma once

#include "Libraries.hpp"

namespace GameCore::City { struct CityReligiousPressure; }

namespace GameCore::City {

using CityReligiousPressureList = eastl::vector<GameCore::City::CityReligiousPressure, eastl::allocator>;

} // namespace GameCore::City
