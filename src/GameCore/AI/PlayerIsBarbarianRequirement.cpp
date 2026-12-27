#include "GameCore/AI/PlayerIsBarbarianRequirement.hpp"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/Player/Instance.hpp"
#include "au/GameCore/AI/PlayerIsBarbarianRequirement.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x20f0040
GameRequirementAnalysis::DataPtr PlayerIsBarbarianRequirement::InitializeData(
    const GameEffects::Arguments&, const GameEffects::ArgumentList&) const {
    return nullptr;
}

// Linux XP2 RVA 0x20f0050
bool PlayerIsBarbarianRequirement::MeetsRequirement(
    GameModifierAnalysis& analysis, DataPtr, AiMapChanges&) const {
    return analysis.Player && analysis.Player->IsBarbarian();
}

} // namespace GameCore::AI
