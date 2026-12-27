#pragma once

#include "Libraries.hpp"

#include "int32.hpp"

namespace GameCore {

enum class FavorChangeReason : int32 { EMERGENCY = 0, RESOLUTION = 1, PROJECTS = 2, DIPLO_VICTORY = 3, GOVERNOR = 4, INFLUENCE = 5, RELIGION = 6, PLUNDER = 7, GREAT_PERSON = 8, REFUND = 9, REQUEST = 10, TRADE = 11, UNKNOWN = -1, };

} // namespace GameCore
