#include "GameCore/AI/PlotAdjacentToWonderRequirement.hpp"

#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "Simulation/PlotRequirements.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20ee1f0
GameRequirementAnalysis::DataPtr PlotAdjacentToWonderRequirement::InitializeData(
    const GameEffects::Arguments&, const GameEffects::ArgumentList&) const {
    return nullptr;
}

// Linux XP2 RVA 0x20ee200
bool PlotAdjacentToWonderRequirement::MeetsRequirement(GameModifierAnalysis& analysis, DataPtr, AiMapChanges& changes) const {
    return Simulation::PlotRequirements::Adjacent(analysis.Plot, changes,
        [](const auto& plot, const AiMapChange* proposal) {
            return (proposal && proposal->AddedWonder != BuildingTypes{-1}) || plot.tile().GetWonderType() != -1;
        });
}

} // namespace GameCore::AI
