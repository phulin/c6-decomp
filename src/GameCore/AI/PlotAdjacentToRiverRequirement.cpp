#include "GameCore/AI/PlotAdjacentToRiverRequirement.hpp"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/City/IInstance.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "au/GameCore/AI/PlotAdjacentToRiverRequirement.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x20ee5f0
GameRequirementAnalysis::DataPtr PlotAdjacentToRiverRequirement::InitializeData(
    const GameEffects::Arguments&, const GameEffects::ArgumentList&) const {
    return nullptr;
}

// Linux XP2 RVA 0x20ee600
bool PlotAdjacentToRiverRequirement::MeetsRequirement(
    GameModifierAnalysis& analysis, DataPtr, AiMapChanges&) const {
    if (analysis.Plot) return analysis.Plot->IsRiver();

    if (analysis.DistrictInstance) {
        const auto* pkPlot = analysis.DistrictInstance->GetPlot();
        if (pkPlot) return pkPlot->IsRiver();
    } else if (analysis.City) {
        const auto* pkPlot = analysis.City->GetPlot();
        if (pkPlot) return pkPlot->IsRiver();
    }
    return false;
}

} // namespace GameCore::AI
