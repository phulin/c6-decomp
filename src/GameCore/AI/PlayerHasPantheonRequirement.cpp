#include "GameCore/AI/PlayerHasPantheonRequirement.hpp"

#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/Player/Instance.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20f09b0
GameRequirementAnalysis::DataPtr PlayerHasPantheonRequirement::InitializeData(
    const GameEffects::Arguments&, const GameEffects::ArgumentList&) const {
    return nullptr;
}

// Linux XP2 RVA 0x20f09c0
bool PlayerHasPantheonRequirement::MeetsRequirement(GameModifierAnalysis& analysis, DataPtr, AiMapChanges&) const {
    return analysis.Player && analysis.Player->GetID() == int(analysis.Opponent);
}

} // namespace GameCore::AI
