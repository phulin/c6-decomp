#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_AdjacentPlotRequirement.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "au/GameEffects/Requirements/AdjacentPlotRequirement.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x2373b90
bool AdjacentPlotRequirement::AdjacentPlotRequirement_OnInitialize(const RequirementParameters&) {
    return true;
}

// Linux XP2 RVA 0x2373ba0
bool AdjacentPlotRequirement::PlotRequirement_OnInitialize(const RequirementParameters& parameters) {
    GameEffects::ArgumentProcessor arguments(parameters);
    m_MinRange = arguments.GetNumericValue("MinRange", FixedPointT<8>(1)).AsInt();
    m_MaxRange = arguments.GetNumericValue("MaxRange", FixedPointT<8>(1)).AsInt();
    return AdjacentPlotRequirement_OnInitialize(parameters);
}

// Linux XP2 RVA 0x2373ca0
GameEffects::RequirementState AdjacentPlotRequirement::TestPlot(
    const GameCore::Map::Plot::Instance* center) {
    const auto* map = GameCore::Context::Globals::GetMap();
    if (!map || !center) return GameEffects::RequirementState::NotMet;

    bool any = false;
    if (IsFixedPlot()) {
        bool allAlways = true;
        bool allNever = true;
        map->IterateNeighbors(center, m_MaxRange,
            // Linux XP2 RVA 0x23fd010
            [&](const GameCore::Map::Plot::Instance* adjacentPlot) {
                if (!allAlways && !allNever && any) return;
                if (map->GetPlotDistance(center->GetIndex(), adjacentPlot->GetIndex()) < m_MinRange) return;
                switch (TestAdjacentPlot(center, adjacentPlot)) {
                case GameEffects::RequirementState::Met:
                    allAlways = allNever = false;
                    any = true;
                    break;
                case GameEffects::RequirementState::NotMet:
                    allAlways = allNever = false;
                    break;
                case GameEffects::RequirementState::AlwaysMet:
                    allNever = false;
                    any = true;
                    break;
                case GameEffects::RequirementState::NeverMet:
                    allAlways = false;
                    break;
                default:
                    break;
                }
            });
        if (allNever) return GameEffects::RequirementState::NeverMet;
        if (allAlways) return GameEffects::RequirementState::AlwaysMet;
    } else {
        map->IterateNeighbors(center, m_MaxRange,
            // Linux XP2 RVA 0x23fd1b0
            [&](const GameCore::Map::Plot::Instance* adjacentPlot) {
                if (any || map->GetPlotDistance(center->GetIndex(), adjacentPlot->GetIndex()) < m_MinRange) return;
                const auto result = TestAdjacentPlot(center, adjacentPlot);
                if (result == GameEffects::RequirementState::Met ||
                    result == GameEffects::RequirementState::AlwaysMet) {
                    any = true;
                }
            });
    }
    return any ? GameEffects::RequirementState::Met : GameEffects::RequirementState::NotMet;
}

} // namespace GameEffects::Requirements
