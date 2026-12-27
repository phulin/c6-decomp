#include "HEXVecConstructors.inl"
#include "Platform/Memory.hpp"
#include "GameCore/AI/PlotAdjacentToImprovementRequirement.hpp"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/AI/AiMapChange.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definitions/GetImprovementDefinitions.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "HEXVec_i.hpp"
#include "au/GameCore/AI/PlotAdjacentToImprovementRequirement.cpp.h"

#include <algorithm>

namespace GameCore::AI {

// Linux XP2 RVA 0x20ee060
GameRequirementAnalysis::DataPtr PlotAdjacentToImprovementRequirement::clone(DataPtr data) const {
    auto* copy = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameRequirementAnalyzers.cpp",
        321, 0x33, 0) AdjacentImprovementData;
    copy->m_improvement = static_cast<const AdjacentImprovementData*>(data)->m_improvement;
    return copy;
}

// Linux XP2 RVA 0x20ede00
GameRequirementAnalysis::DataPtr PlotAdjacentToImprovementRequirement::InitializeData(
    const GameEffects::Arguments& arguments, const GameEffects::ArgumentList&) const {
    const auto improvementIt = arguments.find("ImprovementType");
    if (improvementIt == arguments.end()) return nullptr;

    const auto& improvementDefinitions = Definitions::GetImprovementDefinitions();
    const auto& improvementType = std::find_if(
        improvementDefinitions.begin(), improvementDefinitions.end(),
        [improvementIt](const Definition::Improvement* const& improvement) {
            return improvementIt->second == improvement->GetImprovementType();
        });
    if (improvementType == improvementDefinitions.end()) return nullptr;

    auto* data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameRequirementAnalyzers.cpp",
        288, 0x33, 0) AdjacentImprovementData;
    data->m_improvement = static_cast<ImprovementTypes>(
        (*improvementType)->GetCollectionIndex());
    return data;
}

// Linux XP2 RVA 0x20edf40
bool PlotAdjacentToImprovementRequirement::MeetsRequirement(
    GameModifierAnalysis& analysis, DataPtr data, AiMapChanges& changes) const {
    if (analysis.Plot != nullptr && data != nullptr) {
        HEXVec_i hexLoc(analysis.Plot->GetX(), analysis.Plot->GetY());
        const auto& map = Context::Globals::GetMap();
        ImprovementTypes matchingImprovement =
            static_cast<const AdjacentImprovementData*>(data)->m_improvement;
        bool hasNeighborImprovement = false;
        auto checkForImprovementFcn =
            [&hasNeighborImprovement, matchingImprovement, &changes](
                const Map::Plot::Instance* neighbor) {
                const auto changeIt = std::find_if(
                    changes.begin(), changes.end(),
                    [neighbor](const AiMapChange& change) {
                        return change.PlotIndex == neighbor->GetIndex();
                    });
                if (changeIt != changes.end() &&
                    changeIt->AddedImprovement == matchingImprovement) {
                    hasNeighborImprovement = true;
                }
                if (neighbor->GetImprovementType() == matchingImprovement) {
                    hasNeighborImprovement = true;
                }
            };
        map->IterateRing(analysis.Plot, 1, checkForImprovementFcn);
        if (hasNeighborImprovement) return true;
    }
    return false;
}

} // namespace GameCore::AI
