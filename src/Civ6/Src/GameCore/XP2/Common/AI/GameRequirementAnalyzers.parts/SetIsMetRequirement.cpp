#include "Civ6/Src/GameCore/XP2/Common/AI/GameRequirementAnalyzers.h"
#include "au/GameCore/AI/SetIsMetRequirement.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x20f3890
GameRequirementAnalysis::DataPtr SetIsMetRequirement::InitializeData(
    const GameEffects::Arguments&, const GameEffects::ArgumentList&) const {
    return nullptr;
}

// Linux XP2 RVA 0x20f38a0
bool SetIsMetRequirement::MeetsRequirement(GameModifierAnalysis&, DataPtr, AiMapChanges&) const {
    return true;
}

} // namespace GameCore::AI
