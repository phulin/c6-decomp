#include "GameCore/AI/CityHasReligionRequirement.hpp"

#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/City/Founding.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20ef020
GameRequirementAnalysis::DataPtr CityHasReligionRequirement::InitializeData(
    const GameEffects::Arguments&, const GameEffects::ArgumentList&) const {
    return nullptr;
}

// Linux XP2 RVA 0x20ef030
bool CityHasReligionRequirement::MeetsRequirement(GameModifierAnalysis& analysis, DataPtr, AiMapChanges&) const {
    return analysis.City && (analysis.Religion == ReligionTypes{-1} ||
        analysis.City->GetReligion().GetMajorityReligion() == int(analysis.Religion));
}

} // namespace GameCore::AI
