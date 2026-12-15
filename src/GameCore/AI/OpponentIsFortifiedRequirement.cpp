#include "GameCore/AI/OpponentIsFortifiedRequirement.hpp"

#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameCore/Unit/Operations/Fortify.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20efa90
GameRequirementAnalysis::DataPtr OpponentIsFortifiedRequirement::InitializeData(
    const GameEffects::Arguments&, const GameEffects::ArgumentList&) const {
    return nullptr;
}

// Linux XP2 RVA 0x20efaa0
bool OpponentIsFortifiedRequirement::MeetsRequirement(GameModifierAnalysis& analysis, DataPtr, AiMapChanges&) const {
    return analysis.Unit && Simulation::Fortify::GetFortifyTurns(analysis.Unit->operations) > 0;
}

} // namespace GameCore::AI
