#pragma once

#include "Libraries.hpp"

namespace GameCore::City { struct FreePowerSource; }

namespace GameCore::City {

using FreePowerSourceList = eastl::vector<GameCore::City::FreePowerSource, eastl::allocator>;

} // namespace GameCore::City
