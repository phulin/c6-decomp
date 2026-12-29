#include "Civ6/Src/GameCore/XP2/Common/AI/GameRequirementAnalyzers.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Governors.h"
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
