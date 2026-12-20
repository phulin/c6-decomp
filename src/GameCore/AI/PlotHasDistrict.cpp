#include "GameCore/AI/PlotHasDistrict.hpp"

#include "GameCore/AI/AiMapChange.hpp"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "Types/Vector.hpp"

#include <algorithm>

namespace GameCore::AI {

// Linux XP2 RVA 0x20f09f0
GameRequirementAnalysis::DataPtr PlotHasDistrict::InitializeData(
    const GameEffects::Arguments&, const GameEffects::ArgumentList&) const {
    return nullptr;
}

// Linux XP2 RVA 0x20f0a00
bool PlotHasDistrict::MeetsRequirement(GameModifierAnalysis& analysis, DataPtr, AiMapChanges& changes) const {
    if (!analysis.Plot) return false;
    const auto proposal = std::find_if(changes.begin(), changes.end(),
        // Linux XP2 RVA 0x20f2fe0
        [index = analysis.Plot->plot.index](const AiMapChange& change) { return change.PlotIndex == index; });
    if (proposal != changes.end() && proposal->AddedDistrict != DistrictTypes{-1}) return true;
    return analysis.Plot->GetDistrictType() != -1;
}

} // namespace GameCore::AI
