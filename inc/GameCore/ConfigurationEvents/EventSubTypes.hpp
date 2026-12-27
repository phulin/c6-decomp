#pragma once

#include "Libraries.hpp"

namespace GameCore::ConfigurationEvents {

enum class EventSubTypes : unsigned int { PLAYER_INITIALIZED = 595451304, PLAYER_UNINITIALIZED = 1171016281, PLAYER_CIVILIZATION_CHANGED = static_cast<unsigned int>(-14727607), SOURCE_WORLD_BUILDER = 212608518, SOURCE_CONFIGURATION_FILE = 321492296, SOURCE_SAVE_GAME = 837089746, };

} // namespace GameCore::ConfigurationEvents
