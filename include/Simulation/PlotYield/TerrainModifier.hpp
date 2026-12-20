#pragma once

#include "Simulation/PlotYield/Change.hpp"

namespace Simulation::PlotYield {

struct TerrainModifier {
    Index terrain, improvement;
    Change change;
};

struct TerrainClassModifier {
    Index improvement;
    Change change;
};

} // namespace Simulation::PlotYield
