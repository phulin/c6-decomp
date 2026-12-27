#include "GameCore/AI/PlotAdjacentToLakeRequirement.hpp"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/IInstance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "au/GameCore/AI/PlotAdjacentToLakeRequirement.cpp.h"

#include <functional>

namespace GameCore::AI {

// Linux XP2 RVA 0x20edae0
GameRequirementAnalysis::DataPtr PlotAdjacentToLakeRequirement::InitializeData(
    const GameEffects::Arguments&, const GameEffects::ArgumentList&) const {
    return nullptr;
}

// Linux XP2 RVA 0x20edaf0
bool PlotAdjacentToLakeRequirement::MeetsRequirement(
    GameModifierAnalysis& analysis, DataPtr, AiMapChanges&) const {
    if (analysis.Plot) {
        const auto& map = Context::Globals::GetMap();
        bool hasNeighborLake = false;
        // Linux XP2 RVA 0x20f2830
        const auto checkForDistrictFcn =
            [&hasNeighborLake](const Map::Plot::Instance* plot) {
                if (plot->IsLake()) hasNeighborLake = true;
            };
        map->IterateRing(analysis.Plot, 1, checkForDistrictFcn);
        if (hasNeighborLake) return true;
    }
    return false;
}

} // namespace GameCore::AI
