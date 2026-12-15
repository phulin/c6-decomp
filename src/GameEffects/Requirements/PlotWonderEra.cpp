#include "GameEffects/Requirements/PlotWonderEra.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x254de30
PlotWonderEra::PlotWonderEra(Simulation::Requirements::PlotConditions& data)
    : Simulation::Requirements::PlotLeaf(data) {}

// Linux XP2 RVA 0x2390840
void PlotWonderEra::GetTypeInfo(GameEffects::TypeInfo&) {}

} // namespace GameEffects::Requirements
