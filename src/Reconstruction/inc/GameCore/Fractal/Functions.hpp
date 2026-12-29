#pragma once

#include "Reconstruction/inc/Libraries.hpp"

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Fractal {

// XP2 declaration 0x2d32a60
GameCore::DirectionTypes EstimateDirection(int iDX, int iDY);

} // namespace GameCore::Fractal
