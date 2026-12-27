#pragma once

#include "Libraries.hpp"

namespace GameCore::Player { class CityResource; }

#include "Types/LinearAlloc/Default.hpp"
#include "Types/Vector.hpp"

namespace GameCore::Player {

using CityResourceAllocationArray = ::Types::Vector<GameCore::Player::CityResource, ::Types::LinearAlloc::Default<1, 0> >;

} // namespace GameCore::Player
