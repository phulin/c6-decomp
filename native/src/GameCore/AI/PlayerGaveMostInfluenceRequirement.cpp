#include "GameCore/AI/PlayerGaveMostInfluenceRequirement.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20f08b0
GameRequirementAnalysis::DataPtr PlayerGaveMostInfluenceRequirement::InitializeData(
    const GameEffects::Arguments&, const GameEffects::ArgumentList&) const {
    return nullptr;
}

} // namespace GameCore::AI
