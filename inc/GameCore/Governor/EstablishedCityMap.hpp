#pragma once

#include "Libraries.hpp"

namespace GameCore::Player { class CityID; }

namespace GameCore::Governor {

using EstablishedCityMap = eastl::map<GameCore::Player::CityID, int, eastl::less<GameCore::Player::CityID>, eastl::allocator>;

} // namespace GameCore::Governor
