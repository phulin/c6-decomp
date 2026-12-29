#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Messages {

enum class MessageTypes : unsigned int { TURN_COMPLETE = 1901889489, AI_PROCESSED = 1338386794, INITIAL_AI_PROCESSED = static_cast<unsigned int>(-1848267722), QUEUE_UNIT_OPERATION = 1014000027, START_UNIT_COMMAND = static_cast<unsigned int>(-1542092837), };

} // namespace GameCore::Messages

namespace GameCore::Messages::Parameters {

enum class Types : unsigned int { NONE = 0, PASSES = static_cast<unsigned int>(-284250887), REASON = 884977781, TURN_START = static_cast<unsigned int>(-995125987), PLAYER_KICKED = static_cast<unsigned int>(-241606703), PLAYER_SNAPSHOTTYPE = static_cast<unsigned int>(-876198750), PLAYER_ISHOST = 1193737111, PLAYER_SWAP_TARGET = static_cast<unsigned int>(-1428600429), PLAYER_MODS_REMAINING = static_cast<unsigned int>(-800082126), PLAYER_MODS_REQUIRED = static_cast<unsigned int>(-1752577530), GAME_NAME = static_cast<unsigned int>(-808788930), GAME_PAUSED = static_cast<unsigned int>(-2033862696), CLOUD_NOTIFY_TYPE = 1617278415, CLOUD_MATCH_ID = static_cast<unsigned int>(-185752117), PAYLOAD = static_cast<unsigned int>(-2104071184), };

} // namespace GameCore::Messages::Parameters
