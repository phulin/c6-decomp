#include "GameCore/AI/PlayerIsReligionFounderRequirement.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20f00b0
GameRequirementAnalysis::DataPtr PlayerIsReligionFounderRequirement::InitializeData(
    const GameEffects::Arguments&, const GameEffects::ArgumentList&) const {
    return nullptr;
}

} // namespace GameCore::AI
