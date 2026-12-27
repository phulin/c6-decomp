#include "GameCore/AI/PlotAdjacentToCoastRequirement.hpp"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/IInstance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "au/GameCore/AI/PlotAdjacentToCoastRequirement.cpp.h"

#include <functional>

namespace GameCore::AI {

// Linux XP2 RVA 0x20eda20
GameRequirementAnalysis::DataPtr PlotAdjacentToCoastRequirement::InitializeData(
    const GameEffects::Arguments&, const GameEffects::ArgumentList&) const {
    return nullptr;
}

// Linux XP2 RVA 0x20eda30
bool PlotAdjacentToCoastRequirement::MeetsRequirement(
    GameModifierAnalysis& analysis, DataPtr, AiMapChanges&) const {
    if (analysis.Plot) {
        const auto& map = Context::Globals::GetMap();
        bool hasNeighborCoast = false;
        // Linux XP2 RVA 0x20f2740
        const auto checkForDistrictFcn =
            [&hasNeighborCoast](const Map::Plot::Instance* plot) {
                if (plot->IsShallowWater()) hasNeighborCoast = true;
            };
        map->IterateRing(analysis.Plot, 1, checkForDistrictFcn);
        if (hasNeighborCoast) return true;
    }
    return false;
}

} // namespace GameCore::AI
