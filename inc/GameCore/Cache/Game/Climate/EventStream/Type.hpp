#pragma once

#include "Libraries.hpp"

#include "uint.hpp"

namespace GameCore::Cache::Game::Climate::EventStream {

enum class Type : uint { GAME_CLIMATE_EVENT = static_cast<uint>(-1129745441), GAME_CLIMATE_RESOURCE_CONSUMED = 30713988, GAME_CLIMATE_STORM = 1988864317, GAME_CLIMATE_DROUGHT = 1965328811, GAME_CLIMATE_CARBON_SEQUESTERED = 200534196, GAME_CLIMATE_ONE_OFF = 1158933002, };

} // namespace GameCore::Cache::Game::Climate::EventStream
