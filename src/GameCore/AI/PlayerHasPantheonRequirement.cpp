#include "GameCore/AI/PlayerHasPantheonRequirement.hpp"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/Player/Instance.hpp"
#include "au/GameCore/AI/PlayerHasPantheonRequirement.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x20f09b0
GameRequirementAnalysis::DataPtr PlayerHasPantheonRequirement::InitializeData(
    const GameEffects::Arguments&, const GameEffects::ArgumentList&) const {
    return nullptr;
}

// Linux XP2 RVA 0x20f09c0
bool PlayerHasPantheonRequirement::MeetsRequirement(
    GameModifierAnalysis& analysis, DataPtr, AiMapChanges&) const {
    if (!analysis.Player) return false;
    return analysis.Player->GetID() == analysis.Opponent;
}

} // namespace GameCore::AI
