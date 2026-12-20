#include "GameCore/AI/PlayerInGoldenAgeRequirement.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20f0940
GameRequirementAnalysis::DataPtr PlayerInGoldenAgeRequirement::InitializeData(
    const GameEffects::Arguments&, const GameEffects::ArgumentList&) const {
    return nullptr;
}

} // namespace GameCore::AI
