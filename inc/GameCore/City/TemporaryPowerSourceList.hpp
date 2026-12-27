#pragma once

#include "Libraries.hpp"

namespace GameCore::City { struct TemporaryPowerSource; }

namespace GameCore::City {

using TemporaryPowerSourceList = eastl::vector<GameCore::City::TemporaryPowerSource, eastl::allocator>;

} // namespace GameCore::City
