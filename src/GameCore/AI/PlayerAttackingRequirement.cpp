#include "GameCore/AI/PlayerAttackingRequirement.hpp"
#include "au/GameCore/AI/PlayerAttackingRequirement.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x20effe0
GameRequirementAnalysis::DataPtr PlayerAttackingRequirement::InitializeData(
    const GameEffects::Arguments&, const GameEffects::ArgumentList&) const {
    return nullptr;
}

// Linux XP2 RVA 0x20efff0
bool PlayerAttackingRequirement::MeetsRequirement(GameModifierAnalysis&, DataPtr, AiMapChanges&) const {
    return true;
}

} // namespace GameCore::AI
