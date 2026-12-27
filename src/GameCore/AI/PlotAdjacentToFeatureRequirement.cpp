#include "HEXVecConstructors.inl"
#include "Platform/Memory.hpp"
#include "GameCore/AI/PlotAdjacentToFeatureRequirement.hpp"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Feature.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Map/Feature/Instance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "HEXVec_i.hpp"
#include "au/GameCore/AI/PlotAdjacentToFeatureRequirement.cpp.h"

#include <algorithm>

namespace GameCore::AI {

// Linux XP2 RVA 0x20edba0
GameRequirementAnalysis::DataPtr PlotAdjacentToFeatureRequirement::InitializeData(
    const GameEffects::Arguments& arguments, const GameEffects::ArgumentList&) const {
    const auto featureIt = arguments.find("FeatureType");
    if (featureIt == arguments.end()) return nullptr;

    const auto& featureDefinitions = Definitions::GetFeatureDefinitions();
    const auto featureType = std::find_if(featureDefinitions.begin(), featureDefinitions.end(),
        [featureIt](const Definition::Feature* const& feature) {
            return featureIt->second == feature->GetFeatureType();
        });
    if (featureType == featureDefinitions.end()) return nullptr;

    auto* data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameRequirementAnalyzers.cpp",
        237, 0x33, 0) AdjacentFeatureData;
    data->m_feature = FeatureTypes((*featureType)->GetCollectionIndex());
    return data;
}

// Linux XP2 RVA 0x20edce0
bool PlotAdjacentToFeatureRequirement::MeetsRequirement(
    GameModifierAnalysis& analysis, DataPtr data, AiMapChanges&) const {
    if (analysis.Plot != nullptr && data != nullptr) {
        HEXVec_i hexLoc(analysis.Plot->GetX(), analysis.Plot->GetY());
        const auto& map = Context::Globals::GetMap();
        FeatureTypes matchingFeature =
            static_cast<const AdjacentFeatureData*>(data)->m_feature;
        bool hasNeighborFeature = false;
        auto checkForFeatureFcn = [&hasNeighborFeature, matchingFeature](
            const Map::Plot::Instance* plot) {
            if (plot->GetFeature().GetType() == matchingFeature)
                hasNeighborFeature = true;
        };
        map->IterateRing(analysis.Plot, 1, checkForFeatureFcn);
        if (hasNeighborFeature) return true;
    }
    return false;
}

// Linux XP2 RVA 0x20eddb0
GameRequirementAnalysis::DataPtr PlotAdjacentToFeatureRequirement::clone(DataPtr data) const {
    auto* copy = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameRequirementAnalyzers.cpp",
        268, 0x33, 0) AdjacentFeatureData;
    copy->m_feature = static_cast<const AdjacentFeatureData*>(data)->m_feature;
    return copy;
}

} // namespace GameCore::AI
