#include "GameCore/AI/PlotIsHillsRequirement.hpp"

#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/Map/Plot/Instance.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20f11a0
GameRequirementAnalysis::DataPtr PlotIsHillsRequirement::InitializeData(
    const GameEffects::Arguments&, const GameEffects::ArgumentList&) const {
    return nullptr;
}

// Linux XP2 RVA 0x20f11b0
bool PlotIsHillsRequirement::MeetsRequirement(GameModifierAnalysis& analysis, DataPtr, AiMapChanges&) const {
    return analysis.Plot && analysis.Plot->tile().IsHills(analysis.Plot->terrain.world.build.yields.defs);
}

} // namespace GameCore::AI
