#include "GameCore/AI/PlayerIsMinorCivRequirement.hpp"

#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/Game/Initialization.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20f0070
GameRequirementAnalysis::DataPtr PlayerIsMinorCivRequirement::InitializeData(
    const GameEffects::Arguments&, const GameEffects::ArgumentList&) const {
    return nullptr;
}

// Linux XP2 RVA 0x20f0080
bool PlayerIsMinorCivRequirement::MeetsRequirement(GameModifierAnalysis& analysis, DataPtr, AiMapChanges&) const {
    if (!analysis.Player || !analysis.Player->game) return false;
    const auto& game = *analysis.Player->game;
    const auto id = analysis.Player->GetID();
    return !game.IsMajor(id) && !game.IsBarbarian(id);
}

} // namespace GameCore::AI
