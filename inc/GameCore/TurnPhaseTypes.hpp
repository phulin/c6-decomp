#pragma once

#include "Libraries.hpp"

#include "uint.hpp"

namespace GameCore {

enum class TurnPhaseTypes : uint { NO_TURN_PHASE = static_cast<uint>(-1), TURNPHASE_SINGLEPLAYER = 709171261, TURNPHASE_SIMULTANEOUS = static_cast<uint>(-1700022593), };

} // namespace GameCore
