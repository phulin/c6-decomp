#pragma once

#include "Libraries.hpp"

namespace GameCore::AI {

enum class OffTurnProcessingStatus : int { NOT_PROCESSED = 0, PROCESSED_CONTINUE = 1, PROCESSED_STOP = 2, };

} // namespace GameCore::AI
