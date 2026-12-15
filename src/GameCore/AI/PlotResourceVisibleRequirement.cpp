#include "GameCore/AI/PlotResourceVisibleRequirement.hpp"
#include "GameCore/Player/Instance.hpp"

#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Map/Instance.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20f1b10
GameRequirementAnalysis::DataPtr PlotResourceVisibleRequirement::InitializeData(
    const GameEffects::Arguments&, const GameEffects::ArgumentList&) const {
    return nullptr;
}

// Linux XP2 RVA 0x20f1b20
bool PlotResourceVisibleRequirement::MeetsRequirement(GameModifierAnalysis& analysis, DataPtr, AiMapChanges&) const {
    if (!analysis.Plot || !analysis.Player) return false;
    const auto* map = Context::Globals::GetMap();
    // XP2 tests the raw resource index for nonzero, including the -1 sentinel.
    return map && map->GetPlayerVisibility().GetRevealedResourceType(
        int(analysis.Player->GetID()), analysis.Plot->plot.index) != 0;
}

} // namespace GameCore::AI
