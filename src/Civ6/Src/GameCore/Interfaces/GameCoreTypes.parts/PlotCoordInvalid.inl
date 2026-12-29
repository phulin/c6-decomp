#pragma once

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore {

// Linux XP2 RVA 0x1fe5510
inline void PlotCoord::SetInvalid() { x = y = INVALID_COORD; }

} // namespace GameCore
