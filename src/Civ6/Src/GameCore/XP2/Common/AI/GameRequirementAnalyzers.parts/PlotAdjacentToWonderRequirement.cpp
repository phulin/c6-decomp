#include "Civ6/Src/GameCore/XP2/Common/AI/GameRequirementAnalyzers.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/MapChanges.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "au/GameCore/AI/PlotAdjacentToWonderRequirement.cpp.h"

#include <algorithm>
#include <functional>

namespace GameCore::AI {

// Linux XP2 RVA 0x20ee1f0
GameRequirementAnalysis::DataPtr PlotAdjacentToWonderRequirement::InitializeData(
    const GameEffects::Arguments&, const GameEffects::ArgumentList&) const {
    return nullptr;
}

// Linux XP2 RVA 0x20ee200
bool PlotAdjacentToWonderRequirement::MeetsRequirement(
    GameModifierAnalysis& analysis, DataPtr, AiMapChanges& changes) const {
    if (analysis.Plot) {
        const auto& map = Context::Globals::GetMap();
        bool hasNeighborWonder = false;
        // Linux XP2 RVA 0x20f2c90
        const auto checkForWonderFcn =
            [&hasNeighborWonder, &changes](const Map::Plot::Instance* plot) {
                const auto change = std::find_if(changes.begin(), changes.end(),
                    // Linux XP2 RVA 0x20f2d30
                    [plot](const AiMapChange& change) {
                        return change.PlotIndex == plot->GetIndex();
                    });
                if (change != changes.end() && change->AddedWonder != static_cast<BuildingTypes>(-1)) {
                    hasNeighborWonder = true;
                }
                if (plot->GetCityAttributes().GetWonderType() != static_cast<BuildingTypes>(-1)) {
                    hasNeighborWonder = true;
                }
            };
        map->IterateRing(analysis.Plot, 1, checkForWonderFcn);
        return hasNeighborWonder;
    }
    return false;
}

} // namespace GameCore::AI
