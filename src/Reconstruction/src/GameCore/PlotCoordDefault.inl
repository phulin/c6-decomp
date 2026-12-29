#pragma once

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore {

// OperationSupport.cpp sees this constructor inline. PlotCoordInvalid.cpp
// defines it out of line for files that only need the declaration.
inline PlotCoord::PlotCoord() : TPlotCoord2(INVALID_COORD, INVALID_COORD) {}

} // namespace GameCore
