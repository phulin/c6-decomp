#include "GameCore/AI/PlotAdjacentToCoastRequirement.hpp"

#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "Simulation/PlotRequirements.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20eda20
GameRequirementAnalysis::DataPtr PlotAdjacentToCoastRequirement::InitializeData(
    const GameEffects::Arguments&, const GameEffects::ArgumentList&) const {
    return nullptr;
}

// Linux XP2 RVA 0x20eda30
bool PlotAdjacentToCoastRequirement::MeetsRequirement(GameModifierAnalysis& analysis, DataPtr, AiMapChanges&) const {
    return Simulation::PlotRequirements::Adjacent(analysis.Plot, Simulation::PlotRequirements::IsShallowWater);
}

} // namespace GameCore::AI
