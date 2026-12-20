#include "GameCore/AI/CityHasGovernorRequirement.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20eebb0
GameRequirementAnalysis::DataPtr CityHasGovernorRequirement::InitializeData(
    const GameEffects::Arguments&, const GameEffects::ArgumentList&) const {
    return nullptr;
}

} // namespace GameCore::AI
