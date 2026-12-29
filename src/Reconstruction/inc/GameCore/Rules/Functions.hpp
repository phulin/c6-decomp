#pragma once

#include "Reconstruction/inc/Libraries.hpp"

#include "Civ6/Src/GameCore/Shared/Utilities_FixedPointBufferVector.h"

namespace GameCore::Rules {

// XP2 declaration 0x2bf5770
void Add(GameCore::FixedPointBufferVector * paOut, const GameCore::FixedPointBufferVector & aAdd);
// XP2 declaration 0x2bf5810
void Add(GameCore::FixedPointBufferVector * paOut, const GameCore::FixedPointBufferVector & aAdd1, const GameCore::FixedPointBufferVector & aAdd2);

} // namespace GameCore::Rules
