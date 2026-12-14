#pragma once

#include "XP2/Types.hpp"

namespace Simulation { struct Rebase; }
namespace Simulation::DistrictConstruction { struct World; }

namespace GameCore::Unit {

void AdjustParent(Instance* unit, const PlotCoord& location,
                  Simulation::DistrictConstruction::World& districts, Simulation::Rebase& bases);
} // namespace GameCore::Unit
