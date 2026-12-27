#pragma once

#include "Libraries.hpp"

namespace GameCore {

enum class SlotStatus : int { SS_OPEN = 0, SS_COMPUTER = 1, SS_CLOSED = 2, SS_TAKEN = 3, SS_OBSERVER = 4, SS_CANDIDATE_COMPUTER = 5, SS_MAX_SLOT_STATUS = 6, };

} // namespace GameCore
