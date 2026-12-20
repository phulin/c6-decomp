#include "GameCore/AI/PlotAdjacentToRiverRequirement.hpp"

#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Map/Instance.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20ee5f0
GameRequirementAnalysis::DataPtr PlotAdjacentToRiverRequirement::InitializeData(
    const GameEffects::Arguments&, const GameEffects::ArgumentList&) const {
    return nullptr;
}

// Linux XP2 RVA 0x20ee600
bool PlotAdjacentToRiverRequirement::MeetsRequirement(GameModifierAnalysis& analysis, DataPtr, AiMapChanges&) const {
    if (analysis.Plot) return analysis.Plot->IsRiver();
    const auto* map = Context::Globals::GetMap();
    if (!map || (!analysis.DistrictInstance && !analysis.City)) return false;
    const auto* site = analysis.DistrictInstance ? analysis.DistrictInstance->GetPlot(map->grid)
                                                 : analysis.City->GetPlot(map->grid);
    return site && map->BorrowPlot(site->index)->IsRiver();
}

} // namespace GameCore::AI
