#include "GameCore/AI/CityHasGovernorRequirement.hpp"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Player/Governors.hpp"
#include "au/GameCore/AI/CityHasGovernorRequirement.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x20eebb0
GameRequirementAnalysis::DataPtr CityHasGovernorRequirement::InitializeData(
    const GameEffects::Arguments&, const GameEffects::ArgumentList&) const {
    return nullptr;
}

// Linux XP2 RVA 0x20eebc0
bool CityHasGovernorRequirement::MeetsRequirement(
    GameModifierAnalysis& analysis, DataPtr, AiMapChanges&) const {
    if (!analysis.City) return false;
    if (analysis.Governor != GameCore::GovernorTypes::NO_GOVERNOR) return true;
    return GameCore::Player::Governors::Get(analysis.City->GetOwner())
        .GetAssignedGovernor(analysis.City) != nullptr;
}

} // namespace GameCore::AI
