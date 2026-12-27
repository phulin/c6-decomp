#include "GameCore/AI/CityHasReligionRequirement.hpp"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Religion.hpp"
#include "au/GameCore/AI/CityHasReligionRequirement.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x20ef020
GameRequirementAnalysis::DataPtr CityHasReligionRequirement::InitializeData(
    const GameEffects::Arguments&, const GameEffects::ArgumentList&) const {
    return nullptr;
}

// Linux XP2 RVA 0x20ef030
bool CityHasReligionRequirement::MeetsRequirement(GameModifierAnalysis& analysis, DataPtr, AiMapChanges&) const {
    if (analysis.City) {
        if (analysis.Religion == static_cast<ReligionTypes>(-1)) return true;
        if (analysis.City->GetReligion().GetMajorityReligion() == analysis.Religion) return true;
    }
    return false;
}

} // namespace GameCore::AI
