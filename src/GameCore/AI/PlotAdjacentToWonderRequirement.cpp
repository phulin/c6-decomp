#include "GameCore/AI/PlotAdjacentToWonderRequirement.hpp"

#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "Simulation/PlotRequirements.hpp"

#include <algorithm>

namespace GameCore::AI {

// Linux XP2 RVA 0x20ee1f0
GameRequirementAnalysis::DataPtr PlotAdjacentToWonderRequirement::InitializeData(
    const GameEffects::Arguments&, const GameEffects::ArgumentList&) const {
    return nullptr;
}

// Linux XP2 RVA 0x20ee200
bool PlotAdjacentToWonderRequirement::MeetsRequirement(GameModifierAnalysis& analysis, DataPtr, AiMapChanges& changes) const {
    bool matched = false;
    Simulation::PlotRequirements::VisitAdjacent(analysis.Plot,
        // Linux XP2 RVA 0x20f2c90
        [&matched, &changes](const Map::Plot::Instance* plot) {
            const auto proposal = std::find_if(changes.begin(), changes.end(),
                // Linux XP2 RVA 0x20f2d30
                [plot](const AiMapChange& change) { return change.PlotIndex == plot->plot.index; });
            matched |= proposal != changes.end() && proposal->AddedWonder != BuildingTypes{-1};
            matched |= plot->tile().GetWonderType() != -1;
        });
    return matched;
}

} // namespace GameCore::AI
