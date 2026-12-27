#pragma once

#include "Libraries.hpp"

namespace GameCore::Messages {

enum class MessageTypes : unsigned int { TURN_COMPLETE = 1901889489, AI_PROCESSED = 1338386794, INITIAL_AI_PROCESSED = static_cast<unsigned int>(-1848267722), QUEUE_UNIT_OPERATION = 1014000027, START_UNIT_COMMAND = static_cast<unsigned int>(-1542092837), };

} // namespace GameCore::Messages
