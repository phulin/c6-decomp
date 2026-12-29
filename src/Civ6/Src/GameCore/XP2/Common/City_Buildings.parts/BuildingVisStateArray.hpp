#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Events::BuildingEvent { struct BuildingVisState1; }

namespace GameCore::City {

using BuildingVisStateArray = eastl::vector<GameCore::Events::BuildingEvent::BuildingVisState1, eastl::allocator>;

} // namespace GameCore::City
