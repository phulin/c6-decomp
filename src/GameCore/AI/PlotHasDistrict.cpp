#include "GameCore/AI/PlotHasDistrict.hpp"

#include "GameCore/AI/AiMapChange.hpp"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "Types/Vector.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20f09f0
GameRequirementAnalysis::DataPtr PlotHasDistrict::InitializeData(
    const GameEffects::Arguments&, const GameEffects::ArgumentList&) const {
    return nullptr;
}

// Linux XP2 RVA 0x20f0a00
bool PlotHasDistrict::MeetsRequirement(GameModifierAnalysis& analysis, DataPtr, AiMapChanges& changes) const {
    if (!analysis.Plot) return false;
    for (const auto& change : changes) {
        if (change.PlotIndex != analysis.Plot->plot.index) continue;
        if (change.AddedDistrict != DistrictTypes{-1}) return true;
        break;
    }
    return analysis.Plot->GetDistrictType() != -1;
}

} // namespace GameCore::AI
