#include "GameCore/AI/PlayerIsReligionFounderRequirement.hpp"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Religion.hpp"
#include "au/GameCore/AI/PlayerIsReligionFounderRequirement.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x20f00b0
GameRequirementAnalysis::DataPtr PlayerIsReligionFounderRequirement::InitializeData(
    const GameEffects::Arguments&, const GameEffects::ArgumentList&) const {
    return nullptr;
}

// Linux XP2 RVA 0x20f00c0
bool PlayerIsReligionFounderRequirement::MeetsRequirement(
    GameModifierAnalysis& analysis, DataPtr, AiMapChanges&) const {
    if (analysis.Religion == GameCore::ReligionTypes::NO_RELIGION) return true;
    if (!analysis.Player) return false;
    return analysis.Player->GetReligion().IsReligionCreatedBy(
        analysis.Religion, analysis.Player->GetID());
}

} // namespace GameCore::AI
