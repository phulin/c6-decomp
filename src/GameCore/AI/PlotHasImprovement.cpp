#include "GameCore/AI/PlotHasImprovement.hpp"
#include "GameCore/AI/AiMapChange.hpp"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "au/GameCore/AI/PlotHasImprovement.cpp.h"

#include <algorithm>

namespace GameCore::AI {

// Linux XP2 RVA 0x20f0ab0
GameRequirementAnalysis::DataPtr PlotHasImprovement::InitializeData(
    const GameEffects::Arguments&, const GameEffects::ArgumentList&) const {
    return nullptr;
}

// Linux XP2 RVA 0x20f0ac0
bool PlotHasImprovement::MeetsRequirement(
    GameModifierAnalysis& analysis, DataPtr, AiMapChanges& changes) const {
    if (analysis.Plot) {
        const int plotIndex = analysis.Plot->GetIndex();
        const auto change = std::find_if(changes.begin(), changes.end(),
            // Linux XP2 RVA 0x20f2ff0
            [plotIndex](const AiMapChange& change) {
                return change.PlotIndex == plotIndex;
            });
        if (change != changes.end() && change->AddedImprovement != static_cast<ImprovementTypes>(-1)) return true;
        return analysis.Plot->GetImprovementType() != static_cast<ImprovementTypes>(-1);
    }
    return false;
}

} // namespace GameCore::AI
