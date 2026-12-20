#include "GameCore/AI/HasDenouncedRequirement.hpp"

#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/Diplomacy/Manager.hpp"
#include "GameCore/Player/Instance.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20ef550
GameRequirementAnalysis::DataPtr HasDenouncedRequirement::InitializeData(
    const GameEffects::Arguments&, const GameEffects::ArgumentList&) const {
    return nullptr;
}

// Linux XP2 RVA 0x20ef560
bool HasDenouncedRequirement::MeetsRequirement(GameModifierAnalysis& analysis, DataPtr, AiMapChanges&) const {
    if (!analysis.Player || analysis.Opponent == PlayerTypes{-1}) return false;
    const auto* diplomacy = analysis.Player->GetDiplomacy();
    return diplomacy && diplomacy->HasDenounced(int(analysis.Opponent));
}

} // namespace GameCore::AI
