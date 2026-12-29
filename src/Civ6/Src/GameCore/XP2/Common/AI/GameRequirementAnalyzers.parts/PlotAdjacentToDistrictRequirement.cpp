#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.parts/GameRequirementAnalysis.inl"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameRequirementAnalyzers.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/MapChanges.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "au/GameCore/AI/PlotAdjacentToDistrictRequirement.cpp.h"

#include <algorithm>

namespace GameCore::AI {

// Linux XP2 RVA 0x20ed790
GameRequirementAnalysis::DataPtr PlotAdjacentToDistrictRequirement::InitializeData(
    const GameEffects::Arguments& arguments, const GameEffects::ArgumentList&) const {
    const auto districtIt = arguments.find("DistrictType");
    if (districtIt == arguments.end()) return nullptr;

    auto* data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameRequirementAnalyzers.cpp",
        130, 0x33, 0) AdjacentDistrictData;
    const auto& districtDefinitions = Definitions::GetDistrictDefinitions();
    const auto districtType = std::find_if(
        districtDefinitions.begin(), districtDefinitions.end(),
        // Linux XP2 RVA 0x20f2470
        [&districtIt](const Definition::District* const& district) {
            return districtIt->second == district->GetDistrictType();
        });
    if (districtType != districtDefinitions.end()) {
        data->m_district = static_cast<DistrictTypes>(static_cast<int>((*districtType)->GetCollectionIndex()));
    }
    return data;
}

// Linux XP2 RVA 0x20ed8e0
bool PlotAdjacentToDistrictRequirement::MeetsRequirement(
    GameModifierAnalysis& analysis, DataPtr data, AiMapChanges& changes) const {
    if (analysis.Plot != nullptr && data != nullptr) {
        const auto& map = Context::Globals::GetMap();
        DistrictTypes matchingDistrict =
            static_cast<const AdjacentDistrictData*>(data)->m_district;
        bool hasNeighborDistrict = false;
        // Linux XP2 RVA 0x20f25b0
        auto checkForDistrictFcn =
            [&hasNeighborDistrict, matchingDistrict, &changes](const Map::Plot::Instance* plot) {
                const auto change = std::find_if(changes.begin(), changes.end(),
                    // Linux XP2 RVA 0x20f2650
                    [plot](const AiMapChange& change) {
                        return change.PlotIndex == plot->GetIndex();
                    });
                if (change != changes.end() && change->AddedDistrict == matchingDistrict) {
                    hasNeighborDistrict = true;
                }
                if (plot->GetCityAttributes().GetDistrictType() == matchingDistrict) {
                    hasNeighborDistrict = true;
                }
            };
        map->IterateRing(analysis.Plot, 1, checkForDistrictFcn);
        if (hasNeighborDistrict) return true;
    }
    return false;
}

// Linux XP2 RVA 0x20ed9d0
GameRequirementAnalysis::DataPtr PlotAdjacentToDistrictRequirement::clone(DataPtr data) const {
    // Linux XP2 RVA 0x20f38b0
    auto* copy = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameRequirementAnalyzers.cpp",
        169, 0x33, 0) AdjacentDistrictData;
    copy->m_district = static_cast<const AdjacentDistrictData*>(data)->m_district;
    return copy;
}

} // namespace GameCore::AI

#include "CivTech/Libs/Math/Common/Math_Hex.parts/HEXVecConstructors.inl"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Feature_Instance.h"
#include "CivTech/Libs/Math/Common/Math_Hex.h"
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

#include "CivTech/Libs/Math/Common/Math_Hex.parts/HEXVecConstructors.inl"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
#include "Reconstruction/inc/GameCore/Definitions/GetImprovementDefinitions.hpp"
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
