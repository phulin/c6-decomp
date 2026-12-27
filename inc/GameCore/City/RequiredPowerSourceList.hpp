#pragma once

#include "Libraries.hpp"

namespace GameCore::City { struct RequiredPowerSource; }

namespace GameCore::City {

using RequiredPowerSourceList = eastl::vector<GameCore::City::RequiredPowerSource, eastl::allocator>;

} // namespace GameCore::City
