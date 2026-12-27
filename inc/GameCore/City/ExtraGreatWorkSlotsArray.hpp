#pragma once

#include "Libraries.hpp"

namespace GameCore::City { struct ExtraGreatWorkSlots; }

#include "Types/LinearAlloc/Default.hpp"
#include "Types/Vector.hpp"

namespace GameCore::City {

using ExtraGreatWorkSlotsArray = ::Types::Vector<GameCore::City::ExtraGreatWorkSlots, ::Types::LinearAlloc::Default<1, 0> >;

} // namespace GameCore::City
