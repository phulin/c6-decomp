#include "GameEffects/Requirements/PlotAnyAdjacentResource.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x25d4b50
PlotAnyAdjacentResource::PlotAnyAdjacentResource(Simulation::Requirements::PlotConditions& data)
    : AdjacentPlotRequirement(data) {}

// Linux XP2 RVA 0x23c5680
void PlotAnyAdjacentResource::GetTypeInfo(GameEffects::TypeInfo&) {}

} // namespace GameEffects::Requirements
