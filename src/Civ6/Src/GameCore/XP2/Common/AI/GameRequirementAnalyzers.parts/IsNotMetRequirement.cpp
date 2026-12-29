#include "Civ6/Src/GameCore/XP2/Common/AI/GameRequirementAnalyzers.h"
#include "au/GameCore/AI/IsNotMetRequirement.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x20f3850
GameRequirementAnalysis::DataPtr IsNotMetRequirement::InitializeData(
    const GameEffects::Arguments&, const GameEffects::ArgumentList&) const {
    return nullptr;
}

// Linux XP2 RVA 0x20f3860
bool IsNotMetRequirement::MeetsRequirement(
    GameModifierAnalysis&, DataPtr, AiMapChanges&) const {
    return false;
}

} // namespace GameCore::AI
