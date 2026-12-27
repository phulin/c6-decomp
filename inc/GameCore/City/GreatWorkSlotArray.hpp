#pragma once

#include "Libraries.hpp"

namespace GameCore::City { class GreatWorkSlot; }

#include "Types/LinearAlloc/Default.hpp"
#include "Types/Vector.hpp"

namespace GameCore::City {

using GreatWorkSlotArray = ::Types::Vector<GameCore::City::GreatWorkSlot, ::Types::LinearAlloc::Default<1, 0> >;

} // namespace GameCore::City
