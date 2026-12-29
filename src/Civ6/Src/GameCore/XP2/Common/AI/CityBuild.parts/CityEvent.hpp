#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::AI {

enum class CityEvent : int { DEFAULT = 0, UNIT_OR_BUILDING = 1, DISTRICT = 2, IMPROVEMENT = 3, WONDER = 4, UNDER_THREAT = 5, NUM_CITY_EVENTS = 6, };

} // namespace GameCore::AI
