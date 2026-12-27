#pragma once

#include "Libraries.hpp"

#include "uint.hpp"

namespace GameCore {

enum class RelicSource : uint { NO_RELIC_SOURCE = static_cast<uint>(-1), RELIC_SOURCE_RELIGIOUS_UNIT = 1850281424, RELIC_SOURCE_TRIBAL_VILLAGE = static_cast<uint>(-1177250059), RELIC_SOURCE_GOVERNOR = static_cast<uint>(-1194502233), RELIC_SOURCE_CITY_STATE = static_cast<uint>(-384508266), RELIC_SOURCE_NATURAL_WONDER = 684187125, };

} // namespace GameCore
