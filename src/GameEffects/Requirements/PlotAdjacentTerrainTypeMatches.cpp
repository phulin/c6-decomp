#include "GameEffects/Requirements/PlotAdjacentTerrainTypeMatches.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x25d3ab0
PlotAdjacentTerrainTypeMatches::PlotAdjacentTerrainTypeMatches(Simulation::Requirements::PlotConditions& data)
    : AdjacentPlotRequirement(data) {}

// Linux XP2 RVA 0x23c4c40
void PlotAdjacentTerrainTypeMatches::GetTypeInfo(GameEffects::TypeInfo&) {}

} // namespace GameEffects::Requirements
