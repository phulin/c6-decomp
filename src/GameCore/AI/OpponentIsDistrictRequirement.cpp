#include "GameCore/AI/OpponentIsDistrictRequirement.hpp"

#include "GameCore/AI/GameModifierAnalysis.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20efa70
GameRequirementAnalysis::DataPtr OpponentIsDistrictRequirement::InitializeData(
    const GameEffects::Arguments&, const GameEffects::ArgumentList&) const {
    return nullptr;
}

// Linux XP2 RVA 0x20efa80
bool OpponentIsDistrictRequirement::MeetsRequirement(GameModifierAnalysis& analysis, DataPtr, AiMapChanges&) const {
    return analysis.DistrictInstance != nullptr;
}

} // namespace GameCore::AI
