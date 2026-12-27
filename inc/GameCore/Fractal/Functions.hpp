#pragma once

#include "Libraries.hpp"

#include "GameCore/DirectionTypes.hpp"

namespace GameCore::Fractal {

// XP2 declaration 0x2d32a60
GameCore::DirectionTypes EstimateDirection(int iDX, int iDY);

} // namespace GameCore::Fractal
