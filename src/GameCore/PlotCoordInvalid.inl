#pragma once

#include "GameCore/PlotCoord.hpp"

namespace GameCore {

// Linux XP2 RVA 0x1fe5510
inline void PlotCoord::SetInvalid() { x = y = INVALID_COORD; }

} // namespace GameCore
