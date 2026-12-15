#include "GameEffects/Requirements/PlotImprovementTagMatches.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x2544070
PlotImprovementTagMatches::PlotImprovementTagMatches(Simulation::Requirements::PlotConditions& data)
    : Simulation::Requirements::PlotLeaf(data) {}

// Linux XP2 RVA 0x238d9f0
void PlotImprovementTagMatches::GetTypeInfo(GameEffects::TypeInfo&) {}

} // namespace GameEffects::Requirements
