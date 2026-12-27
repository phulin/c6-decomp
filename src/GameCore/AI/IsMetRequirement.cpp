#include "GameCore/AI/IsMetRequirement.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20f3830
GameRequirementAnalysis::DataPtr IsMetRequirement::InitializeData(
    const GameEffects::Arguments&, const GameEffects::ArgumentList&) const {
    return nullptr;
}

// Linux XP2 RVA 0x20f3840
bool IsMetRequirement::MeetsRequirement(GameModifierAnalysis&, DataPtr, AiMapChanges&) const {
    return true;
}

} // namespace GameCore::AI
