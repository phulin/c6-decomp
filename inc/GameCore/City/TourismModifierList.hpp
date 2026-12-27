#pragma once

#include "Libraries.hpp"

namespace GameCore::City { struct TourismModifier; }

namespace GameCore::City {

using TourismModifierList = eastl::vector<GameCore::City::TourismModifier, eastl::allocator>;

} // namespace GameCore::City
