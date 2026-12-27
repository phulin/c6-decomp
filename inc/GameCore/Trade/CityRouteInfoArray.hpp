#pragma once

#include "Libraries.hpp"

namespace GameCore::Trade { struct CityRouteInfo; }

namespace GameCore::Trade {

using CityRouteInfoArray = eastl::vector<GameCore::Trade::CityRouteInfo, eastl::allocator>;

} // namespace GameCore::Trade
