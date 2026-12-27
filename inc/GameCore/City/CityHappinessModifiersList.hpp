#pragma once

#include "Libraries.hpp"

namespace GameCore::City { struct HappinessModifiers; }

namespace GameCore::City {

using CityHappinessModifiersList = eastl::vector<GameCore::City::HappinessModifiers, eastl::allocator>;

} // namespace GameCore::City
