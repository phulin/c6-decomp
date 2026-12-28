#include "GameCore/AI/PlotHasDistrict.hpp"
#include "GameCore/AI/AiMapChange.hpp"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/Map/Plot/CityAttributes.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "au/GameCore/AI/PlotHasDistrict.cpp.h"

#include <algorithm>

namespace GameCore::AI {

// Linux XP2 RVA 0x20f09f0
GameRequirementAnalysis::DataPtr PlotHasDistrict::InitializeData(
    const GameEffects::Arguments&, const GameEffects::ArgumentList&) const {
    return nullptr;
}

// Linux XP2 RVA 0x20f0a00
bool PlotHasDistrict::MeetsRequirement(
    GameModifierAnalysis& analysis, DataPtr, AiMapChanges& changes) const {
    if (analysis.Plot) {
        const int plotIndex = analysis.Plot->GetIndex();
        const auto change = std::find_if(changes.begin(), changes.end(),
            // Linux XP2 RVA 0x20f2fe0
            [plotIndex](const AiMapChange& change) {
                return change.PlotIndex == plotIndex;
            });
        if (change != changes.end() && change->AddedDistrict != static_cast<DistrictTypes>(-1)) return true;
        return analysis.Plot->GetCityAttributes().GetDistrictType() != static_cast<DistrictTypes>(-1);
    }
    return false;
}

} // namespace GameCore::AI
