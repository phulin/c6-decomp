#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::ConfigurationEvents {

enum EventTypes { PLAYER_CHANGED = 799417643, PLAYER_VALUE_CHANGED = 1829978708, MAP_CHANGED = 122866407, MAP_VALUE_CHANGED = -1629005251, GAME_CHANGED = -1517644180, GAME_VALUE_CHANGED = 779060372, USER_CHANGED = 1749415753, USER_VALUE_CHANGED = 1778759087, PLAYERS_UNSERIALIZED = -203681304, };

} // namespace GameCore::ConfigurationEvents

namespace GameCore::ConfigurationEvents {

enum class EventSubTypes : unsigned int { PLAYER_INITIALIZED = 595451304, PLAYER_UNINITIALIZED = 1171016281, PLAYER_CIVILIZATION_CHANGED = static_cast<unsigned int>(-14727607), SOURCE_WORLD_BUILDER = 212608518, SOURCE_CONFIGURATION_FILE = 321492296, SOURCE_SAVE_GAME = 837089746, };

} // namespace GameCore::ConfigurationEvents
