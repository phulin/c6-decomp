#include "GameCore/AI/NeverMetRequirement.hpp"
#include "au/GameCore/AI/NeverMetRequirement.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x20f3870
GameRequirementAnalysis::DataPtr NeverMetRequirement::InitializeData(
    const GameEffects::Arguments&, const GameEffects::ArgumentList&) const {
    return nullptr;
}

// Linux XP2 RVA 0x20f3880
bool NeverMetRequirement::MeetsRequirement(GameModifierAnalysis&, DataPtr, AiMapChanges&) const {
    return false;
}

} // namespace GameCore::AI
