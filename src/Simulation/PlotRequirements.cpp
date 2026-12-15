#include "Simulation/PlotRequirements.hpp"

namespace Simulation::PlotRequirements {

bool IsShallowWater(const GameCore::Map::Plot::Instance& plot) {
    const auto& tile = plot.tile();
    const auto& defs = plot.terrain.world.build.yields.defs;
    const auto type = static_cast<unsigned>(tile.GetTerrainType());
    Movement::Plot view{};
    view.water = tile.IsWater(defs);
    if (type < defs.terrains.size()) view.terrain_shallow = defs.terrains[type].IsShallowWater();
    return view.IsShallowWater();
}

} // namespace Simulation::PlotRequirements
