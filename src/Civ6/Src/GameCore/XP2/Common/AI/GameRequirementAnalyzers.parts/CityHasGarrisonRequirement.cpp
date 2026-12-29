#include "Civ6/Src/GameCore/XP2/Common/AI/GameRequirementAnalyzers.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "au/GameCore/AI/CityHasGarrisonRequirement.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x20eeb80
GameRequirementAnalysis::DataPtr CityHasGarrisonRequirement::InitializeData(
    const GameEffects::Arguments&, const GameEffects::ArgumentList&) const {
    return nullptr;
}

// Linux XP2 RVA 0x20eeb90
bool CityHasGarrisonRequirement::MeetsRequirement(GameModifierAnalysis& analysis, DataPtr, AiMapChanges&) const {
    // The AI estimate uses population even when no unit occupies the city.
    return analysis.City && analysis.City->GetPopulation() > 8;
}

} // namespace GameCore::AI
