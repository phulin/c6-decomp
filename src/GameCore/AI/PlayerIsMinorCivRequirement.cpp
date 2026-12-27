#include "GameCore/AI/PlayerIsMinorCivRequirement.hpp"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/Player/Instance.hpp"
#include "au/GameCore/AI/PlayerIsMinorCivRequirement.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x20f0070
GameRequirementAnalysis::DataPtr PlayerIsMinorCivRequirement::InitializeData(
    const GameEffects::Arguments&, const GameEffects::ArgumentList&) const {
    return nullptr;
}

// Linux XP2 RVA 0x20f0080
bool PlayerIsMinorCivRequirement::MeetsRequirement(GameModifierAnalysis& analysis, DataPtr, AiMapChanges&) const {
    return analysis.Player && !analysis.Player->IsMajor() && !analysis.Player->IsBarbarian();
}

} // namespace GameCore::AI
