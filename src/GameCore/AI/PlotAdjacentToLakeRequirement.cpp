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
    bool matched = false;
    Simulation::PlotRequirements::VisitAdjacent(analysis.Plot,
        // Linux XP2 RVA 0x20f2830
        [&matched](const Map::Plot::Instance* plot) {
            matched |= plot->terrain.land.IsLake(plot->plot);
        });
    return matched;
}

} // namespace GameCore::AI
