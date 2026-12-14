#include "GameCore/AI/PlayerAtPeaceRequirement.hpp"

#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/AI/WarEvaluation.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20f0000
GameRequirementAnalysis::DataPtr PlayerAtPeaceRequirement::InitializeData(
    const GameEffects::Arguments&, const GameEffects::ArgumentList&) const {
    return nullptr;
}

// Linux XP2 RVA 0x20f0010
bool PlayerAtPeaceRequirement::MeetsRequirement(GameModifierAnalysis& analysis, DataPtr, AiMapChanges&) const {
    if (!analysis.Player || analysis.Opponent == PlayerTypes{-1}) return false;
    namespace eval = Simulation::WarEvaluation;
    return !eval::AtWar(*analysis.Player, int(analysis.Opponent), eval::Relations(*analysis.Player));
}

} // namespace GameCore::AI
