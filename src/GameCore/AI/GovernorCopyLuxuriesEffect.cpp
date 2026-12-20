#include "GameCore/AI/GovernorCopyLuxuriesEffect.hpp"

#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Player/Resources.hpp"
#include "Simulation/YieldAnalysis.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20d2350
GameEffectAnalysis::AnalysisData* GovernorCopyLuxuriesEffect::InitializeData(
    const GameEffects::ArgumentList&) const {
    return nullptr;
}

// Linux XP2 RVA 0x20d2360
bool GovernorCopyLuxuriesEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData*, AiMapChanges&) const {
    if (!analysis.City || !analysis.Player) return true;
    const auto* game = analysis.Player->game;
    const auto* owner = game ? game->GetPlayer(analysis.City->GetOwner()) : nullptr;
    const auto* stock = owner ? owner->GetResources() : nullptr;
    if (!stock) return false;
    for (const auto& row : Definitions::GetResourceDefinitions()) {
        // XP2 compares the resource type hash to a class literal.
        if (row->GetResourceTypeHash() != 0xa9f06a65u) continue;
        const auto type = ResourceTypes(row->GetCollectionIndex());
        if (stock->GetResourceAmount(int(type), Simulation::ResourceOwnership::Owned, true) <= 0) continue;
        if (!analysis.Player->GetResources()) return false;
        const auto value = ValueManager::GainResourceValue(*analysis.Player, type, 1,
            FixedPoint{analysis.DiscountRate}, analysis.StartTurn, analysis.TimeHorizon);
        Simulation::YieldAnalysis::Accumulate(analysis, value.AsInt());
    }
    return true;
}

} // namespace GameCore::AI
