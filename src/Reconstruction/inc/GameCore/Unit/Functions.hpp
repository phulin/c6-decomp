#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore { struct PlotCoord; }
namespace GameCore::Unit { class Instance; }

namespace GameCore::Unit {

// XP2 declaration 0x2c41200
void AdjustParent(GameCore::Unit::Instance * pkInstance, const GameCore::PlotCoord & kLocation);

} // namespace GameCore::Unit
