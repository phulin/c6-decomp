#include "GameCore/AI/PlotAdjacentToLakeRequirement.hpp"

#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "Simulation/PlotRequirements.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20edae0
GameRequirementAnalysis::DataPtr PlotAdjacentToLakeRequirement::InitializeData(
    const GameEffects::Arguments&, const GameEffects::ArgumentList&) const {
    return nullptr;
}

// Linux XP2 RVA 0x20edaf0
bool PlotAdjacentToLakeRequirement::MeetsRequirement(GameModifierAnalysis& analysis, DataPtr, AiMapChanges&) const {
    return Simulation::PlotRequirements::Adjacent(analysis.Plot, [](const auto& plot) {
        return plot.terrain.land.IsLake(plot.plot);
    });
}

} // namespace GameCore::AI
