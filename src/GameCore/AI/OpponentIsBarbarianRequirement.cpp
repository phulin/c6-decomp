#include "GameCore/AI/OpponentIsBarbarianRequirement.hpp"

#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Initialization.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20efa40
GameRequirementAnalysis::DataPtr OpponentIsBarbarianRequirement::InitializeData(
    const GameEffects::Arguments&, const GameEffects::ArgumentList&) const {
    return nullptr;
}

// Linux XP2 RVA 0x20efa50
bool OpponentIsBarbarianRequirement::MeetsRequirement(GameModifierAnalysis& analysis, DataPtr, AiMapChanges&) const {
    if (analysis.Opponent == PlayerTypes{-1}) return true;
    const auto& opponent = Context::Globals::GetPlayer(analysis.Opponent);
    return opponent.game && opponent.game->IsBarbarian(opponent.GetID());
}

} // namespace GameCore::AI
