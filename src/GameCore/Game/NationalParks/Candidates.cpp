#include "GameCore/Game/NationalParks/Candidates.hpp"

namespace Simulation::CultureOperations {

std::array<const Plot*, 4> diamond(const GameCore::Map::IInstance& map, const Plot* base) {
    if (!base) return {};
    const auto* nw = map.GetAdjacentPlot(base->location, 5);
    return {base, nw, map.GetAdjacentPlot(base->location, 0),
            nw ? map.GetAdjacentPlot(nw->location, 0) : nullptr};
}

} // namespace Simulation::CultureOperations
