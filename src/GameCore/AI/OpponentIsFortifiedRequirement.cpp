#include "GameCore/AI/OpponentIsFortifiedRequirement.hpp"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/Unit/Instance.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20efa90
GameRequirementAnalysis::DataPtr OpponentIsFortifiedRequirement::InitializeData(
    const GameEffects::Arguments&, const GameEffects::ArgumentList&) const {
    return nullptr;
}

// Linux XP2 RVA 0x20efaa0
bool OpponentIsFortifiedRequirement::MeetsRequirement(GameModifierAnalysis& analysis, DataPtr, AiMapChanges&) const {
    return analysis.Unit && analysis.Unit->GetFortifyTurns() > 0;
}

} // namespace GameCore::AI
