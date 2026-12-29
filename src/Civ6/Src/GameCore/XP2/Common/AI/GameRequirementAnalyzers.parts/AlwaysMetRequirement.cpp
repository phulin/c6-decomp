#include "Civ6/Src/GameCore/XP2/Common/AI/GameRequirementAnalyzers.h"
#include "au/GameCore/AI/AlwaysMetRequirement.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x20f3810
GameRequirementAnalysis::DataPtr AlwaysMetRequirement::InitializeData(
    const GameEffects::Arguments&, const GameEffects::ArgumentList&) const {
    return nullptr;
}

// Linux XP2 RVA 0x20f3820
bool AlwaysMetRequirement::MeetsRequirement(GameModifierAnalysis&, DataPtr, AiMapChanges&) const {
    return true;
}

} // namespace GameCore::AI
